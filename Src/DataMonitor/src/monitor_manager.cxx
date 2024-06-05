#include "monitor_manager.h"
#include "monitor_catselect.h"
#include <chrono>

//ROOT static variables allocation
bool monitor_manager::running=false;
bool monitor_manager::stopped=false;

TApplication* monitor_manager::monitor_app=new TApplication("monitor",0,nullptr);

int monitor_manager::id[N_PARALLEL];
int monitor_manager::last_forced=0;
monitor_fifo<std::string> monitor_manager::fifos[N_PARALLEL];
TThread* monitor_manager::workers[N_PARALLEL];

std::mutex monitor_manager::event_mut;

// monitor_fifo<std::string> monitor_manager::ev_buffer=monitor_fifo<std::string>();

parser_t monitor_manager::parser=0;


/*
void* monitor_manager::process_worker(void* arg){
    monitor_event my_event;
    while(!stopped){
        std::string ms=monitor_manager::ev_buffer.get();
        if(monitor_manager::parser(ms,&my_event)){
            for(int i=0;i<monitor_manager::the_histos.size();i++){
                monitor_manager::the_histos[i]->Fill(my_event);
            }
        }
    }
}*/



double monitor_manager::parse(std::string *data,monitor_event* ev){
    const auto t0=std::chrono::steady_clock::now();
    if(!monitor_manager::parser(*data,ev)){
        return -1;
    }
    const auto t1=std::chrono::steady_clock::now();
    const std::chrono::duration<double> diff = t1 - t0;
    return diff.count();
}

void* monitor_manager::process_worker(void* arg){
    int Thread_ID=*((int*)arg);
    monitor_fifo<std::string> *my_fifo=&(monitor_manager::fifos[Thread_ID]);
    int nEvent=0;
    printf("Launched worker %d\n",Thread_ID);
    monitor_event my_event;
    std::string ms;
    while(!stopped){
        if(!my_fifo->get(10,&ms)){
            printf("Worker %d timeout\n",Thread_ID);
            if(Thread_ID==0) continue; //thread 0 must be indestructible
            printf("Worker %d exiting due to inactivity\n",Thread_ID);
            return nullptr;
        }
    /*
             //if(Thread_ID==1) continue;
             const std::chrono::duration<double> diff = std::chrono::steady_clock::now() - last_received;
             if(diff.count()>1){
                 printf("Worker %d exiting due to inactivity\n",Thread_ID);
                 std::lock_guard<std::mutex> lock(threadlock);
                 nthreads--;
                 return nullptr;
             }
             else{
                 continue;
             }
        }*/
        double tparse=monitor_manager::parse(&ms,&my_event);
        if(tparse>=0){
            nEvent++;
            const auto t0=std::chrono::steady_clock::now();
            for(int i=0;i<monitor_manager::the_histos.size();i++){
                monitor_manager::the_histos[i]->Fill(my_event);
            }
            const auto t1=std::chrono::steady_clock::now();
            const std::chrono::duration<double> diff = t1 - t0;
            double tfill=diff.count();
//             printf("Worker %d Event %d : Parsing(%lfs) Filling(%lfs)\n",Thread_ID,nEvent,tparse,tfill);
            stat_histos[0]->Fill(tparse*1e6);
            stat_histos[1]->Fill(tfill*1e6);
        }
    }
    printf("Worker %d exited correctly\n",Thread_ID);
    return nullptr;
}

void monitor_manager::printThreadState(int id){
    if(workers[id]==nullptr){
        printf("Worker %d : NULL\n",id);
        return;
    }
    auto var=workers[id]->GetState();
    printf("Worker %d : ",id);
    switch(var){
        case TThread::kInvalidState:
            printf("kInvalid\n");
            break;
        case TThread::kNewState:
            printf("kNew\n");
            break;
        case TThread::kRunningState:
            printf("kRunning\n");
            break;
        case TThread::kTerminatedState:
            printf("kTerminated\n");
            break;
        case TThread::kFinishedState:
            printf("kFinished\n");
            break;
        case TThread::kCancelingState:
            printf("kCanceling\n");
            break;
        case TThread::kCanceledState:
            printf("kCanceled\n");
            break;
        case TThread::kDeletingState:
            printf("kDeleting\n");
            break;
        default:
            printf("ERROR!!!!!\n");
    }
}

int monitor_manager::spawn_thread(){


    int id_nth=-1;
    for(int i=0;i<N_PARALLEL;i++){
        printThreadState(i);
        if(workers[i]==nullptr){
            id_nth=i;
            fifos[i].clear();
            break;
        }
        if(workers[i]->GetState()==TThread::kCanceledState){
            id_nth=i;
            workers[i]->Join();
            delete workers[i];
            fifos[i].clear();
            break;
        }
    }
    if(id_nth<0) return -1;
    char thn[50];
    sprintf(thn,"worker_%d",id_nth+1);
    workers[id_nth]=new TThread(thn,monitor_manager::process_worker,(void*)(&id[id_nth]));
    workers[id_nth]->Run();
    usleep(5000);
    return id_nth;
}
/*
    printf("Spawning new worker thread\n");
    {
        std::lock_guard<std::mutex> lock(threadlock);
        if(nthreads==N_PARALLEL) return;
        if(workers[nthreads]!=nullptr){
            workers[nthreads]->Join();
            delete workers[nthreads];
        }
        nthreads++;
        char thn[50];
        sprintf(thn,"worker_%d",nthreads);
        workers[nthreads-1]=new TThread(thn,monitor_manager::process_worker,nullptr);
    }
    workers[nthreads-1]->Run();
    usleep(5000);
}*/



//Static variables allocation
std::map<std::string,int32_t> monitor_manager::channels_map=std::map<std::string,int32_t>();
std::map<std::string,uint16_t> monitor_manager::variable_map=std::map<std::string,uint16_t>();
std::map<std::string,monitor_histo_info> monitor_manager::histo_info_map=std::map<std::string,monitor_histo_info>();
std::vector<monitor_page*> monitor_manager::the_pages=std::vector<monitor_page*>();
std::map<std::string,std::map<std::string,uint32_t>> monitor_manager::pages_tree=std::map<std::string,std::map<std::string,uint32_t>>();
std::vector<std::string> monitor_manager::the_actual_categories=std::vector<std::string> ();

std::vector<std::string> monitor_manager::the_categories=std::vector<std::string>();

std::vector<monitor_hfiller *> monitor_manager::stat_histos=std::vector<monitor_hfiller *>();

std::map<std::string,uint32_t> monitor_manager::page_map=std::map<std::string,uint32_t>();
uint32_t monitor_manager::current_page=0;
std::vector<monitor_hfiller* > monitor_manager::the_histos=std::vector<monitor_hfiller* >();
std::map<std::string,monitor_hfiller*> monitor_manager::histo_map=std::map<std::string,monitor_hfiller*>();

void monitor_manager::addChannel(std::string ll){
    if(ll.empty()) return;
    if(ll[0]=='#') return;
    if(ll[0]==' ') return;
    char temp[300];
    int32_t ch_id;
    std::istringstream iss(ll);
    iss>>ch_id>>temp;
    try{
        channels_map.at(std::string(temp))=ch_id;
        printf("Warning: Duplicate name found! Overwriting Channel assignment for %s\n",temp);
    }catch(std::out_of_range &e){
        channels_map[std::string(temp)]=ch_id;
    }
}


void monitor_manager::loadChannels(const char* fname,bool add){
    std::ifstream ifs(fname);
    std::string ll;
    printf("Loading Channels from %s\n",fname);
    if(!ifs.is_open()) return;
    if(!add) channels_map.clear();
    char temp[300];
    int32_t ch_id;
    while(getline(ifs,ll)){
        addChannel(ll);/*
        if(ll.empty()) continue;
        if(ll[0]=='#') continue;
        if(ll[0]==' ') continue;
        std::istringstream iss(ll);
        iss>>ch_id>>temp;
        try{
            channels_map.at(std::string(temp))=ch_id;
            printf("Warning: Duplicate name found! Overwriting Channel assignment for %s\n",temp);
        }catch(std::out_of_range &e){
            channels_map[std::string(temp)]=ch_id;
        }*/
    }
    ifs.close();
}

//The function to create the var map must be externally provided (format dependent)
void monitor_manager::addVariables(varfiller_t fill_vmap,bool add){
    if(!add) variable_map.clear();
    fill_vmap(&variable_map);
}

void monitor_manager::addHisto(std::string ll){
    if(ll.empty()) return;
    if(ll[0]=='#') return;
    if(ll[0]==' ') return;
    monitor_histo_info infonow;
    std::istringstream iss(ll);
    iss>>infonow.n_axis>>infonow.h_name>>infonow.def_opt;
    iss>>infonow.xAxis.chan_name>>infonow.xAxis.var_name>>infonow.xAxis.bins>>infonow.xAxis.min>>infonow.xAxis.max;
    infonow.xAxis.parse();
    if(infonow.n_axis==2){
        iss>>infonow.yAxis.chan_name>>infonow.yAxis.var_name>>infonow.yAxis.bins>>infonow.yAxis.min>>infonow.yAxis.max;
        infonow.yAxis.parse();
    }
    try{
        histo_info_map.at(infonow.h_name)=infonow;
        printf("Warning: Duplicate name found! Overwriting Histo assignment for %s\n",infonow.h_name.c_str());
    }catch(std::out_of_range &e){
        histo_info_map[infonow.h_name]=infonow;
    }
}


void monitor_manager::loadHisto(const char* fname,bool add){
    std::ifstream ifs(fname);
    std::string ll;
    printf("Loading Histos from %s\n",fname);
    if(!ifs.is_open()) return;
    if(!add) histo_info_map.clear();
    while(getline(ifs,ll)){
        addHisto(ll);/*
        if(ll.empty()) continue;
        if(ll[0]=='#') continue;
        if(ll[0]==' ') continue;
        monitor_histo_info infonow;
        std::istringstream iss(ll);
        iss>>infonow.n_axis>>infonow.h_name>>infonow.def_opt;
        iss>>infonow.xAxis.chan_name>>infonow.xAxis.var_name>>infonow.xAxis.bins>>infonow.xAxis.min>>infonow.xAxis.max;
        infonow.xAxis.parse();
        if(infonow.n_axis==2){
            iss>>infonow.yAxis.chan_name>>infonow.yAxis.var_name>>infonow.yAxis.bins>>infonow.yAxis.min>>infonow.yAxis.max;
            infonow.yAxis.parse();
        }
        try{
            histo_info_map.at(infonow.h_name)=infonow;
            printf("Warning: Duplicate name found! Overwriting Histo assignment for %s\n",infonow.h_name.c_str());
        }catch(std::out_of_range &e){
            histo_info_map[infonow.h_name]=infonow;
        }*/
    }
    ifs.close();
}

void monitor_manager::addCategory(std::string ll){
    the_actual_categories.push_back(ll);
    pages_tree[ll]=std::map<std::string,uint32_t>();
}

void monitor_manager::addPage(std::string category,std::string ll){
    if(ll.empty()) return;
    if(ll[0]=='#') return;
    if(ll[0]==' ') return;
    monitor_page *pnow=new monitor_page(ll);
    try{
        pages_tree.at(category)[pnow->title]=the_pages.size();
    }catch(std::out_of_range &e){
    }
    the_pages.push_back(pnow);
}

void monitor_manager::loadPages(const char* fname,bool add){

    std::string catname=std::string(fname);
    catname=catname.substr(catname.find_last_of('/')+1);
    catname=catname.substr(0,catname.length()-4);
    addCategory(catname);


    std::ifstream ifs(fname);
    std::string ll;
    printf("Loading Pages from %s\n",fname);
    if(!ifs.is_open()) return;
    if(!add) the_pages.clear();
    while(getline(ifs,ll)){
        addPage(catname,ll);
//         if(ll.empty()) continue;
//         if(ll[0]=='#') continue;
//         if(ll[0]==' ') continue;
//         the_pages.push_back(new monitor_page(ll));
    }

//     page_map.clear();
//     for(int i=0;i<the_pages.size();i++){
//         page_map[the_pages[i]->title]=i;
//     }
    ifs.close();
}

void monitor_manager::mapPages(){
    page_map.clear();
    for(int i=0;i<the_pages.size();i++){
        page_map[the_pages[i]->title]=i;
    }
}

monitor_hfiller* monitor_manager::getHistogram(std::string hname){
    monitor_hfiller *res;
    try{
        res=histo_map.at(hname);
        printf("Histogram Found!\n");
        return res;
    }catch(std::out_of_range &e){
    }
    printf("Histogram not allocated yet! Trying allocation\n");
    try{
        monitor_histo_info infonow=histo_info_map.at(hname);
        printf("Allocating Histo\n");
        if(infonow.n_axis==1){
            printf("Sono in 1D %d\n",infonow.n_axis);
            infonow.print();
            res=new monitor_hfiller1d(infonow);
        }
        else{
            printf("Sono in 2D %d\n",infonow.n_axis);
            infonow.print();
            res=new monitor_hfiller2d(infonow);
        }
        the_histos.push_back(res);
        histo_map[hname]=res;
        printf("Histogram Created!\n");
        return res;
    }catch(std::out_of_range &e){
    }
    printf("Both Histo and initializer missing!\n");
    return nullptr;
}


void monitor_manager::printAll(){
    printf("Dumping VSN\n");
    for (auto it = channels_map.begin(); it != channels_map.end(); ++it){
        printf("%s => %d\n",it->first.c_str(),it->second);
    }
    printf("Dumping Histos\n");
    for (auto it = histo_info_map.begin(); it != histo_info_map.end(); ++it){
        printf("%s => ",it->first.c_str());
        it->second.print();
    }
    printf("Dumping Pages\n");
    for(int i=0;i<the_pages.size();i++){
        the_pages[i]->print();
    }
}

int32_t monitor_manager::parseChannel(std::string name){
    try{
        int32_t v=channels_map.at(name);
        return v;
    }catch(std::out_of_range &e){
        return -1;
    }
}

uint16_t monitor_manager::parseVariable(std::string name){
     try{
        uint16_t v=variable_map.at(name);
        return v;
    }catch(std::out_of_range &e){
        return 0xFFFF;
    }
}

void monitor_manager::Run(parser_t _parser){
    for(int i=0;i<N_PARALLEL;i++) id[i]=i;
    parser=_parser;
    stopped=false;
    //create and launch the TThreads
//     char thn[50];
    spawn_thread(); //Thread 0
    spawn_thread(); //Thread 0
    spawn_thread(); //Thread 0
//     spawn_thread();
//     spawn_thread();
//     for(int i=0;i<N_PARALLEL;i++){
//         sprintf(thn,"worker_%d",i+1);
//         workers[i]=new TThread(thn,monitor_manager::process_worker,nullptr);
//         workers[i]->Run();
//     }
    monitor_app->Run();
}

void monitor_manager::Stop(){
    stopped=true;
    for(int i=0;i<N_PARALLEL;i++){
        if(workers[i]){
            workers[i]->Join();
            delete workers[i];
        }
    }
    monitor_app->Terminate();
}

void monitor_manager::addEvent(std::string event){
    std::lock_guard<std::mutex> lock(event_mut); //Avoids criticalities in dual acq mode
    //first attempt: try loading in any of the alive Threads
    for(int i=0;i<N_PARALLEL;i++){
        //test if thread is existing
        if(workers[i]==nullptr) continue;
        if(fifos[i].set(&event,NSOGLIA_FULL)){
            return;
        }
    }
    //second attempt :: try overloading the first thread
    if(workers[0]!=nullptr){
        if(fifos[0].set(&event,NSOGLIA_SPAWN)){
            return;
        }
    }
    int nth=spawn_thread();
    if(nth>=0) fifos[nth].set(&event);
    else{ //tutti i thread sono pieni
        last_forced++;
        fifos[last_forced].set(&event);
    }
}

/*
    size_t queue_len=ev_buffer.set(event);
    if(queue_len<SOGLIA_SPAWN){
        nsoprasoglia=0;
    }
    else{
        nsoprasoglia++;
        if(nsoprasoglia>=NSOGLIA_SPAWN){
            nsoprasoglia=0;
            spawn_thread();
        }
    }

    if(queue_len>SOGLIA_SPAWN) spawn_thread();
}*/
uint16_t monitor_manager::get_selected_page_index(){
    return  current_page;
}

monitor_page* monitor_manager::get_selected_page(){
    if(current_page<the_pages.size()){
        return the_pages[current_page];
    }
    return nullptr;
}

uint16_t monitor_manager::next_page(){
    current_page=(current_page+1) % the_pages.size();
    return current_page;
}

uint16_t monitor_manager::prev_page(){
    if(current_page==0) current_page=the_pages.size()-1;
    else current_page--;
    return current_page;
}

void monitor_manager::select_page(std::string name){
    try{
        uint32_t np=page_map.at(name);
        select_page(np);
    }catch(std::out_of_range &e){
    }
}

void monitor_manager::select_page(uint32_t index){
    if(index<the_pages.size()){
        current_page=index;
    }
}

size_t monitor_manager::get_page_count(){
    return the_pages.size();
}

std::string monitor_manager::get_page_name(size_t ind){
    if(ind<the_pages.size()) return the_pages[ind]->title;
    return std::string("");
}

void monitor_manager::initialize(varfiller_t fill_vmap,const char* base_cfg_folder){
    addVariables(fill_vmap);
    char fname[100];
    sprintf(fname,"/tmp/monitor_%d.tmp",getpid());
    std::string ll;
    char cmd[500];
    //Load the channel association map
    channels_map.clear();
    sprintf(cmd,"ls %s/Channels/*.chmap > %s",base_cfg_folder,fname);
    system(cmd);
    std::ifstream fchan(fname);
    if(fchan.is_open()){
        while(getline(fchan,ll)){
            printf("Processing line %s\n",ll.c_str());
            loadChannels(ll.c_str(),true);
        }
        fchan.close();
    }

    //Load the Histo definitions
    histo_info_map.clear();
    //add special histo
    addHisto("1 histo_fill hist null null 1000 0 20");
    addHisto("1 histo_parse hist null null 1000 0 200");
    sprintf(cmd,"ls %s/Histograms/*.histo > %s",base_cfg_folder,fname);
    system(cmd);
    std::ifstream fhisto(fname);
    if(fhisto.is_open()){
        while(getline(fhisto,ll)){
            printf("Processing line %s\n",ll.c_str());
            loadHisto(ll.c_str(),true);
        }
        fhisto.close();
    }



    //new way
    sprintf(cmd,"ls %s/Categories/*.cat > %s",base_cfg_folder,fname);
    system(cmd);
    the_categories.clear();
    the_pages.clear();
    pages_tree.clear();
    the_actual_categories.clear();
    addCategory("Statistics");
    //add special page
    addPage("Statistics","Stats 2 1 histo_parse histo_fill");
    std::ifstream fcats(fname);
    if(fcats.is_open()){
        while(getline(fcats,ll)){
            printf("Processing line %s\n",ll.c_str());
            the_categories.push_back(ll);
//             loadPages(ll.c_str(),true);
        }
        fcats.close();
    }

    monitor_catselect *Mcat=new monitor_catselect();
    mapPages();

    printCatTree();
    stat_histos.clear();
    stat_histos.push_back(getHistogram("histo_parse"));
    stat_histos.push_back(getHistogram("histo_fill"));
/*

    //Temporary
    //Load the Page definitions
    sprintf(cmd,"ls %s/Categories/*.cat > %s",base_cfg_folder,fname);
    system(cmd);
    std::ifstream fcats(fname);
    if(fcats.is_open()){
        the_pages.clear();
        while(getline(fcats,ll)){
            printf("Processing line %s\n",ll.c_str());
            loadPages(ll.c_str(),true);
        }
        fcats.close();
    }*/

    sprintf(cmd,"rm %s",fname);
    system(cmd);
}

std::vector<std::string>* monitor_manager::get_categories(){
    return &the_categories;
}


#define printcat(x) printf("\t%s:\n",x.c_str());
#define printpage(x) printf("\t\t%s:\n",x.c_str());
void monitor_manager::printCatTree(){
    printf("ROOT:\n");
    for(int i=0;i<the_actual_categories.size();i++){
        printcat(the_actual_categories[i]);
        std::map<std::string,uint32_t> &pp=pages_tree[the_actual_categories[i]];
        for(auto it=pp.begin();it!=pp.end();++it){
            printpage(it->first);
        }
    }
}

std::vector<std::string>* monitor_manager::get_implemented_cats(){
    return &the_actual_categories;
}

std::map<std::string,std::map<std::string,uint32_t>>* monitor_manager::get_cat_structure(){
    return &pages_tree;
}

