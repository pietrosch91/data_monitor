#include "pFPGANetlistParser.h"

bool replace(std::string& str, const std::string& from, const std::string& to) {
    size_t start_pos = str.find(from);
    if(start_pos == std::string::npos)
        return false;
    str.replace(start_pos, from.length(), to);
    return true;
}

void replaceAll(std::string& str, const std::string& from, const std::string& to) {
    if(from.empty())
        return;
    size_t start_pos = 0;
    char cb,ca;
    int good;
    while((start_pos = str.find(from, start_pos)) != std::string::npos) {
		cb=0;
		if(start_pos!=0) cb=str.at(start_pos-1);
		ca=0;
		good=0;
		if(start_pos+from.length()<str.length()) ca=str.at(start_pos+from.length());		
		if((start_pos==0)||(cb==32)||(cb==9)||(cb==10)){
			if((start_pos+from.length()==str.length())||(ca==32)||(ca==47)||(ca==9)||(ca==10)){
				str.replace(start_pos, from.length(), to);
				start_pos += to.length(); // In case 'to' contains 'from', like replacing 'x' with 'yx'
				good=1;
			}
		}
		if(!good) start_pos += from.length();
		//cout<<from<<"\t"<<to<<endl;
		//cout<<(int)cb<<"\t"<<(int)ca<<endl;
		//cout<<start_pos<<endl;
		//cout<<str<<endl;
    }
}

string getFirstLine(std::string &str){
	 size_t start_pos = 0;
	 start_pos = str.find("\n", 0);
	 return str.substr(0,start_pos);
 }
 
 
string clearFirstLine(std::string &str){
	 size_t start_pos = 0;
	 start_pos = str.find("\n", 0);
	 return str.substr(start_pos+1);
 }

string Strip_number(string &str){
	char c;
	string res=str;
	do{
		//printf("here\n");
		c=res.at(0);
		if((c>47)&&(c<58)) res=res.substr(1);
	}while((c>47)&&(c<58));
	return res;	
}

int Strip_lastnumber(string &str){
	char c;
	string res=str;
	string temp="";
	do{
		//printf("here\n");
		c=res.at(res.length()-1);
		if((c>47)&&(c<58)){
			 res=res.substr(0,res.length()-1);
			 temp=c+temp;
		 }
		//cout<<res<<endl;
	}while((c>47)&&(c<58));
	int p=atoi((char*)temp.c_str());
	str=res;
	return p;	
}

//ClassImp(pFPGANetlistParser);

	pFPGANetlistParser::pFPGANetlistParser(){
	}
	
	
	pFPGANetlistParser::~pFPGANetlistParser(){
	}
	
	void pFPGANetlistParser::ParseFile(char* inName){//,char* outName){
		//NP=NPConst=NPIn=NPOut=NS=NSIn=NSOut=NSInt=NSVis=NPP=NBlocks=NDebuggers=0;
		std::string fname(inName);
		ifstream In;
		In.open(std::string(FPGA_CONFIG_DIR)+"/"+std::string(inName));
		ofstream Out;
		Out.open(std::string("/tmp/parsed_")+std::string(inName));
		string temp;
		vector<string> insigs;
		vector<string> outsigs;	
		vector<string> intsigs;
		vector<string> invars;
		vector<string> outvars;
		vector<string> blocks;
		vector<string> deb;
		vector<int> debnum;
		vector<string> postproc;

		//
		int i;
		int nRead;
		//input signals only from main 
		In>>nRead;
		getline(In,temp);
        //printf("Input Signals=%d\n",nRead);
		for(i=0;i<nRead;i++){
			getline(In,temp);
            //cout<<temp<<endl;
			insigs.push_back(temp);
		}
        //printf("here\n");
		//output signals only from main
		In>>nRead;
		getline(In,temp);
        //printf("Output Signals=%d\n",nRead);
		for(i=0;i<nRead;i++){
			getline(In,temp);
            //cout<<temp<<endl;
			outsigs.push_back(temp);
		}
        //printf("here\n");
		//input parameters only from main
		In>>nRead;
		getline(In,temp);
        //printf("Input Parameters=%d\n",nRead);
		for(i=0;i<nRead;i++){
			getline(In,temp);
            //cout<<temp<<endl;
			invars.push_back(temp);
		}
        //printf("here\n");
		//output parameters contribution from main
		In>>nRead;
		getline(In,temp);
        //printf("Output Parameters=%d\n",nRead);
		for(i=0;i<nRead;i++){
			getline(In,temp);
            //cout<<temp<<endl;
			outvars.push_back(temp);
		}
        //printf("here\n");
		//intermediate signals contribution from main
		In>>nRead;
		getline(In,temp);
        //printf("Intermediate Signals=%d\n",nRead);
		for(i=0;i<nRead;i++){
			getline(In,temp);
            //cout<<temp<<endl;
			intsigs.push_back(temp);
		}
		//Blocks contribution from main
		In>>nRead;
		getline(In,temp);
        //printf("Blocks=%d\n",nRead);
		for(i=0;i<nRead;i++){
			getline(In,temp);
            //cout<<temp<<endl<<Strip_number(temp)<<endl;
			blocks.push_back(Strip_number(temp));
			
		}
		//debuugers from main 
		In>>nRead;
		getline(In,temp);
        //printf("Debuggers=%d\n",nRead);
		for(i=0;i<nRead;i++){
			getline(In,temp);
            //cout<<temp<<endl;
			int num=Strip_lastnumber(temp);
            //cout<<temp<<endl;
            //cout<<num<<endl;
			deb.push_back(temp);
			debnum.push_back(num);
		}
		//postprocs from main
		In>>nRead;
		getline(In,temp);
        //printf("Post Provs=%d\n",nRead);
		for(i=0;i<nRead;i++){
			getline(In,temp);
            //cout<<temp<<endl;
			postproc.push_back(temp);
		}
		//now starts copying blocks and debuggers
        //cout<<"Copying blocks\n";
		vector<string> blockdef;
		vector<string> debdef;
		vector<int> debnumdef;
		int j,k;
		vector<string> debtemp;
		vector<string> blocktemp;
		vector<int> debnumtemp;
		//int block_offset=0;
		//int currDeb=0;
		//int currDebTemp;
		//int loc;
		string blockname,instname,subfname;
		istringstream *sIn;
		int NBMain=blocks.size();
        //cout<<"Number of blocks="<<NBMain<<endl;
		int NDMain=deb.size();
		//int dtemp;
		for(i=0;i<NBMain;i++){
			//sIn=istringstream(blocks[i]);
			sIn=new istringstream(blocks[i]);
            //cout<<blocks[i]<<endl;
			(*sIn)>>blockname;
			if(blockname.compare("FPGA_SIMULATOR")!=0){
				 blockdef.push_back(blocks[i]);//store block
				 for(j=0;j<NDMain;j++){
					if(debnum[j]==i){
						debdef.push_back(deb[j]);
						debnumdef.push_back((int)blockdef.size()-1);
					}
				 }				 
			}
			else{
				(*sIn)>>subfname>>instname;
                //cout<<subfname<<"\t"<<instname<<endl;
				ParseFile((char*)subfname.c_str());//,(char*)(subfname+"_parsed").c_str());
				cout<<"Parsing subfile\n";
				ParseSubFile((char*)(subfname).c_str(),instname,&intsigs,&outvars,&blocktemp,&debtemp,&debnumtemp,&postproc,sIn);//add things and stores new blocks/debuggers in temp vectors
				for(j=0;(unsigned int)j<blocktemp.size();j++){
					blockdef.push_back(blocktemp[j]);
					for(k=0;(unsigned int)k<debtemp.size();k++){
						if(debnumtemp[k]==j){
							debdef.push_back(debtemp[k]);
							debnumdef.push_back((int)blockdef.size()-1);
						}
					}
				}
				for(k=0;k<NDMain;k++){
					if(debnum[k]==i){
						debdef.push_back(deb[k]);
						debnumdef.push_back((int)blockdef.size()-1);
					}
				}
				blocktemp.clear();
				debtemp.clear();
				debnumtemp.clear();
			}
			delete sIn;
		}
		
		
		
		
        //cout<<"printing output....\n";
		int nwrite;
		nwrite=insigs.size();
		Out<<nwrite<<endl;
		for(i=0;i<nwrite;i++) Out<<insigs[i]<<endl;
		nwrite=outsigs.size();
		Out<<nwrite<<endl;
		for(i=0;i<nwrite;i++) Out<<outsigs[i]<<endl;
		nwrite=invars.size();
		Out<<nwrite<<endl;
		for(i=0;i<nwrite;i++) Out<<invars[i]<<endl;
		nwrite=outvars.size();
		Out<<nwrite<<endl;
		for(i=0;i<nwrite;i++) Out<<outvars[i]<<endl;
		nwrite=intsigs.size();
		Out<<nwrite<<endl;
		for(i=0;i<nwrite;i++) Out<<intsigs[i]<<endl;
		nwrite=blockdef.size();
		Out<<nwrite<<endl;
		for(i=0;i<nwrite;i++) Out<<i<<blockdef[i]<<endl;
		nwrite=debdef.size();
		Out<<nwrite<<endl;
		for(i=0;i<nwrite;i++) Out<<debdef[i]<<"  "<<debnumdef[i]<<endl;
		nwrite=postproc.size();
		Out<<nwrite<<endl;
		for(i=0;i<nwrite;i++) Out<<postproc[i]<<endl;
		Out.close();
		In.close();
}
	
		
		
		
	
	
int	pFPGANetlistParser::ParseSubFile(char*inName,string instname,vector<string>* intsigs,vector<string>* outvars,vector<string>* blocks,vector<string>* deb,vector<int> *debnum,vector<string>* postproc,istringstream* sIn){
    //printf("Parsing subfile\n");
	ifstream In;
	In.open(std::string("/tmp/parsed_")+std::string(inName));
	vector<string> Find;
	vector<string> Sub;
	istringstream ssss;
	string temp;
	int nRead;
	int i;
	int num;
	//input substitutions
	In>>nRead;
	getline(In,temp);
	for(i=0;i<nRead;i++){
		getline(In,temp);
        //cout<<temp<<endl;
		ssss.str(temp);
		ssss>>temp;
		Find.push_back(temp);
		(*sIn)>>temp;
		Sub.push_back(temp);
	}
	//output substitutions
	In>>nRead;
	getline(In,temp);
	for(i=0;i<nRead;i++){
		getline(In,temp);
		ssss.str(temp);
        //cout<<temp<<endl;
		ssss>>temp;
		Find.push_back(temp);
		(*sIn)>>temp;
		Sub.push_back(temp);
	}
	//input parameter substitutions
	In>>nRead;
	getline(In,temp);
	for(i=0;i<nRead;i++){
		getline(In,temp);
        //cout<<temp<<endl;
		ssss.str(temp);
		ssss>>temp;
		Find.push_back(temp);
		(*sIn)>>temp;
		Sub.push_back(temp);
	}
	//reading output parameters
	In>>nRead;
	getline(In,temp);
	for(i=0;i<nRead;i++){
		getline(In,temp);
        //cout<<temp<<endl;
		outvars->push_back(instname+":"+temp);
		ssss.str(temp);
		ssss>>temp;
		Find.push_back(temp);
		Sub.push_back(instname+":"+temp);		
	}
	//reading intermediate signals
	In>>nRead;
	getline(In,temp);
	for(i=0;i<nRead;i++){
		getline(In,temp);
        //cout<<temp<<endl;
		intsigs->push_back(instname+":"+temp);
		ssss.str(temp);
		ssss>>temp;
		Find.push_back(temp);
		Sub.push_back(instname+":"+temp);
	}
	//read rest of file in string for substitutions....
	string ROF;
	getline(In,ROF,(char)In.eof());
	for(i=0;(unsigned int)i<Find.size();i++){
		replaceAll(ROF,Find[i],Sub[i]);
		//replaceAll(ROF,Find[i],Sub[i]);
        //cout<<"Replacing -"<<Find[i]<<"- with -"<<Sub[i]<<"-\n";
	}
	//now should be safe to read rest of file and copy it
	istringstream ROFstream;
	ROFstream.str(ROF);
	ROFstream>>nRead;//blocks
	int nb=nRead;
	ROF=clearFirstLine(ROF);
	for(i=0;i<nRead;i++){
		temp=getFirstLine(ROF);
        //cout<<temp<<endl;
		blocks->push_back(Strip_number(temp));
		ROF=clearFirstLine(ROF);
	}	
	ROFstream.str(ROF);
	ROFstream>>nRead;//deb
	ROF=clearFirstLine(ROF);
	for(i=0;i<nRead;i++){
		temp=getFirstLine(ROF);
        //cout<<temp<<endl;
		num=Strip_lastnumber(temp);
		//printf("Num=%d\n",num);
		deb->push_back(temp);
		debnum->push_back(num);
		ROF=clearFirstLine(ROF);
	}
	ROFstream.str(ROF);
	ROFstream>>nRead;//pprocs
	ROF=clearFirstLine(ROF);
	for(i=0;i<nRead;i++){
		temp=getFirstLine(ROF);
        //cout<<temp<<endl;
		postproc->push_back(temp);
		ROF=clearFirstLine(ROF);
	}	
	In.close();
	
	return nb;
}






