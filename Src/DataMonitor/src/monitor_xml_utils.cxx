#include "monitor_xml_utils.h"
#include "tinyexpr.h"
#include "cmath"

using namespace pugi;


bool node_is_leaf(const xml_node &nd) {
    xml_node fc=nd.first_child();
    if(!nd) return true;
    xml_node_type ftp=fc.type();
    int nchilds=0;
    for (xml_node_iterator it = nd.begin(); it != nd.end();++it){
        nchilds++;
    }
    if(nchilds>1) return false;
    if(ftp==xml_node_type::node_pcdata) return true;
    return false;
}

bool node_is_keyword(const xml_node &nd) {
    if(!strcmp(nd.name(),"generator"))return true;
    return false;
}

bool recursive_check(const char* nodetofind,const xml_node &nd){
    if(node_is_leaf(nd)) return false;
    for (xml_node_iterator it = nd.begin(); it != nd.end();++it){
        if(!strcmp(it->name(),nodetofind)){ //the child is as desired
            return true;
        }
        if(recursive_check(nodetofind,*it)){ //check if any subnode is as desired
            return true;
        }
    }
    return false;
}

bool has_keyword_child(const xml_node &nd) {
   return recursive_check("generator",nd);
}

std::string replaceall(std::string orig,std::string query,std::string replace){
    std::string result="";
    std::string src=orig;
    auto lq=query.length();
    while(true){
        auto p=src.find(query);
        if(p==std::string::npos){
            result+=src;
            return result;
        }
        result+=src.substr(0,p)+replace;
        src=src.substr(p+lq);
    }
}

void generate(const xml_node &nd,const std::vector<std::string> query,const std::vector<std::string> replace,std::vector<expr_evaluator> evals,std::ostream &os){
    std::ostringstream oss;
    nd.print(oss);
    std::string data=oss.str();
    data=data.substr(data.find("\n")+1);
    data=data.substr(0,data.rfind("\n"));
    data=data.substr(0,data.rfind("\n")+1);
    for(int i=0;i<query.size();i++){
        data=replaceall(data,query[i],replace[i]);
    }
    for(int i=0;i<evals.size();i++){
        std::string expr_res(evals[i].expr);
        for(int j=0;j<query.size();j++){
            expr_res=replaceall(expr_res,query[j],replace[j]);
        }
        double expr_value=te_interp(expr_res.c_str(),0);
        if(std::isnan(expr_value)){
            printf("malformed expression\n");
            return;
        }
//         std::cout<<"Expression evaluated to "<<(int)expr_value<<std::endl;
        std::ostringstream oss;
        oss<<(int)expr_value;
        data=replaceall(data,evals[i].out_name,oss.str());
    }
    os<<data;
}

void generate_many(const xml_node &nd,const std::vector<std::string> queries,const std::vector<std::vector<std::string>> replace,std::vector<expr_evaluator> evals,std::ostream &os){
    int qsize=queries.size();
    int rsize=replace[0].size();
    if(replace.size()!=qsize){
         printf("ERROR! malformed generator\n");
         return;
    }
    for(int i=1;i<qsize;i++){
        if(replace[i].size()!=rsize){
            printf("ERROR! malformed generator\n");
            return;
        }
    }
    for(int i=0;i<rsize;i++){
        std::vector<std::string> my_replaces;
        for(int j=0;j<qsize;j++){
            my_replaces.push_back(replace[j][i]);
        }
        generate(nd,queries,my_replaces,evals,os);
    }
}


std::vector<std::string> parse_qtxt(std::string qtext){
    std::vector<std::string> result;
    std::string qs=qtext.substr(qtext.find("=>")+2);
    while(true){
        auto cut=qs.find(";");
        if(cut==std::string::npos){
            result.push_back(qs);
            break;
        }
        result.push_back(qs.substr(0,cut));
        qs=qs.substr(cut+1);
    }
    return result;
}

bool parse_qval_element(std::string qtext,std::vector<int> *vout){
    if(!vout) return false;
    int nvalues=0;
    int v1,v2,v3;
    std::string qs=qtext;
    auto first=qs.find(":");
    if(first==std::string::npos){ //solo un numero
        nvalues=1;
        try{
            v1=stoi(qs);
            vout->push_back(v1);
            return true;
        }catch(std::invalid_argument &e){
            return false;
        }
    }
    try{
         v1=stoi(qs.substr(0,first));
    }catch(std::invalid_argument &e){
        return false;
    }
    qs=qs.substr(first+1);
    first=qs.find(":");
    if(first==std::string::npos){ //solo due numero
        nvalues=2;
        try{
            v2=stoi(qs);
            if(v2<v1) return false;
            for(int i=v1;i<=v2;i++){
                vout->push_back(i);
            }
            return true;
        }catch(std::invalid_argument &e){
            return false;
        }
    }
    try{
         v2=stoi(qs.substr(0,first));
         if(v2<v1) return false;
    }catch(std::invalid_argument &e){
        return false;
    }
    qs=qs.substr(first+1);
    first=qs.find(":");
    if(first==std::string::npos){ //solo tre numero
        nvalues=3;
        try{
            v3=stoi(qs);
            if(v3<1) return false;
            for(int i=v1;i<=v2;i+=v3){
                vout->push_back(i);
            }
            return true;
        }catch(std::invalid_argument &e){
            return false;
        }
    }
    return false;
}

std::vector<std::string> parse_qval(std::string qtext){
    std::vector<std::string> result;
    std::vector<int> values;
    std::string qs=qtext.substr(qtext.find("=>")+2);
    while(true){
        auto cut=qs.find(";");
        if(cut==std::string::npos){
            parse_qval_element(qs,&values);
            break;
        }
        parse_qval_element(qs.substr(0,cut),&values);
        qs=qs.substr(cut+1);
    }
    result.reserve(values.size());
    for(int i=0;i<values.size();i++){
        result.push_back(std::to_string(values[i]));
    }
    return result;
}

void generate_node(const xml_node &nd,std::ostream &os){
//     printf("entro in generate_node\n");

    std::vector<std::string> queries;
    std::vector<std::vector<std::string>> replaces;
    std::vector<expr_evaluator> evals;

    for(xml_attribute_iterator it=nd.attributes_begin();it!=nd.attributes_end();++it){
        if(!strcmp(it->name(),"eval")){
            const char* q=it->value();
            std::string qs(q);
            std::string out=(qs.substr(0,qs.find("=")));
            std::string expr=qs.substr(out.size()+1);
            expr_evaluator my_eval;
            my_eval.out_name=(qs.substr(0,qs.find("=")));
            my_eval.expr=qs.substr(my_eval.out_name.size()+1);
            evals.push_back(my_eval);
        }
        else if(!strcmp(it->name(),"query_text")){
            const char* q=it->value();
            std::string qs(q);

            //extract the query
            queries.push_back(qs.substr(0,qs.find("=>")));
            replaces.push_back(parse_qtxt(qs));
        }
        else if(!strcmp(it->name(),"query")){
            const char* q=it->value();
            std::string qs(q);

            //extract the query
            queries.push_back(qs.substr(0,qs.find("=>")));
            replaces.push_back(parse_qval(qs));
        }
    }
    generate_many(nd,queries,replaces,evals,os);
}

std::string print_opener(const xml_node &nd,std::ostream &os){
   std::ostringstream oss;
   nd.print(oss);
   std::string nodetxt=oss.str();
   std::string res=nodetxt.substr(0,nodetxt.rfind("\n"));
   res=res.substr(res.rfind("\n")+1);
   nodetxt=nodetxt.substr(0,nodetxt.find("\n")+1);
   os<<nodetxt;
   return res;
}

void my_recursive_print(const xml_node &nd, std::ostream &os){
    if(node_is_leaf(nd)){
        if(node_is_keyword(nd)){
            printf("ERROR!\n");
        }
        else{
            nd.print(os);
        }
    }
    else{//this is a branch
        if(node_is_keyword(nd)){
            generate_node(nd,os);
        }
        else{
            if(has_keyword_child(nd)){
                std::string closure=print_opener(nd,os);
                for(xml_node_iterator it = nd.begin(); it != nd.end();++it){
                    my_recursive_print(*it,os);
                }
                os<<closure<<"\n";
            }
            else{
               nd.print(os);
            }
        }
    }
}

std::string apply_all_generators(std::string input){
    std::string res=input;
    while(true){
        std::istringstream iss(res);

        pugi::xml_document doc;
        pugi::xml_parse_result result = doc.load(iss);
        if(result.status!=status_ok){
            std::cout << "Load result: " << result.description() <<std::endl;
            //         if (!doc.load_file(fname)){

            return "";
        }

        xml_node db= doc.document_element();
        std::ostringstream oss;
        my_recursive_print(db,oss);
        res=oss.str();
//         printf("Endend Generation\n");

//         std::cout<<res<<"\n\n";
        if(!has_keyword_child(db)){ //All generators succesfully run
            return res;
        }
    }
}

pugi::xml_document load_and_parse(const char* file){
     pugi::xml_document doc;
     pugi::xml_parse_result result = doc.load_file(file);

     if(result.status!=status_ok){
        std::cout << "Load result: " << result.description() <<std::endl;
//         if (!doc.load_file(fname)){
        printf("Error Opening File %s\n",file);
        return xml_document();
     }
     xml_node db= doc.document_element();
     std::ostringstream oss;
     db.print(oss);
     std::string parsed=apply_all_generators(oss.str());
     std::istringstream iss(parsed);
     result = doc.load(iss);
     if(result.status!=status_ok){
        std::cout << "Load result: " << result.description() <<std::endl;
//         if (!doc.load_file(fname)){
        printf("Error Processing parsed data\n");
        return xml_document();
     }
     return doc;
}
