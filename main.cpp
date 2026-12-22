#include <iostream>
#include <fstream>
#include<string>

struct LogEntry {
std::string ip;
std::string timestamp;
std::string endpoint;
int status;
};
//function to parse, we need ip,timestamp,endpoint,status in int.
bool parseLine(const std::string& line, LogEntry& entry){
    
    if(line.find("[")==std::string::npos || line.find(" ")==std::string::npos ){
        return false;
    }
    size_t firstspace=line.find(" ");
    size_t openbracket=line.find("[");
    if(line.find("]",openbracket)==std::string::npos){
        return false;
    }
    size_t closebracket= line.find("]",openbracket);
    entry.ip=line.substr(0,firstspace);
    entry.timestamp =line.substr(openbracket+1,closebracket-openbracket-1);

    if(line.find("\"")==std::string::npos){
        return false;
    }
    size_t openquote=line.find("\"");
    if(line.find("\"",openquote)==std::string::npos){
        return false;
    }
    if(line.find("\\",openquote)==std::string::npos){
        return false;
    }
    size_t closequote=line.find("\"",openquote+1);
    size_t epbackslash=line.find("/",openquote);
    if(line.find(" ",epbackslash)==std::string::npos){
        return false;
    }
    size_t endofep = line.find(" ",epbackslash);    
    entry.endpoint =line.substr(epbackslash,endofep-epbackslash);

    size_t prestatusspace=line.find(" ",closequote);
    size_t poststatusspace=line.find(" ",prestatusspace+1);
    
    entry.status= std::stoi(line.substr(prestatusspace+1,poststatusspace-prestatusspace-1));

    return true;

}

int main(int argc, char* argv[]){
    if(argc<2){
        std::cout<<"Usage: ./ <logfile>\n";
        return 1;
    }
    std::ifstream file(argv[1]);

    if(!file.is_open()){
        std::cout<<"ERROR: could't open file \n";
        return 1;
    }
    //counting number of lines and parsing line
    std::string line;
    int total_requests=0;
    while(std::getline(file,line)){
        LogEntry entry;
    if(parseLine(line,entry)){
        
    }
        if(!line.empty()){
            total_requests++;
        }
    }
    std::cout<<"Total requests are "<<total_requests<<"\n";

}