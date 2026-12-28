#include <iostream>
#include <fstream>
#include<string>
#include<unordered_map>
#include<vector>
#include<algorithm>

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
    if(line.find("/",openquote)==std::string::npos){
        return false;
    }
    size_t closequote=line.find("\"",openquote+1);
    if (closequote == std::string::npos) return false;
    size_t epbackslash=line.find("/",openquote);
    if(line.find(" ",epbackslash)==std::string::npos){
        return false;
    }
    size_t endofep = line.find(" ",epbackslash);    
    entry.endpoint =line.substr(epbackslash,endofep-epbackslash);

    size_t prestatusspace=line.find(" ",closequote);
    if (prestatusspace == std::string::npos) return false;
    size_t poststatusspace=line.find(" ",prestatusspace+1);
    if (poststatusspace == std::string::npos) return false;
    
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
    std::unordered_map<int,int> status_counts;
    std::unordered_map<std::string,int> endpoint_errors;
    int total_requests=0;
    while(std::getline(file,line)){
        LogEntry entry;
    if(parseLine(line,entry)){
      status_counts[entry.status]++;
      if(entry.status>=400) {
        endpoint_errors[entry.endpoint]++;
        
      }
      total_requests++;
    }
        // if(!line.empty()){
        //     total_requests++;
        // }
    }
    std::cout<<"Total requests are "<<total_requests<<"\n";
    for(const auto& pair :status_counts){
        std::cout<<"Code "<<pair.first<<" has status count: "<<pair.second<<"\n";

    }
    std::vector<std::pair<std::string,int>> error_list (endpoint_errors.begin(),endpoint_errors.end());
    std::sort(error_list.begin(),error_list.end(),[](const auto& a,const auto& b){
        return a.second>b.second;
    });
    //now print top 5 error endpoint, but nahh do not use i  0 to 4 loop what if 
    //only 3 endpoints have errors, then it will read outof bound memory and crash!! 
    for (size_t i = 0; i < 5 && i < error_list.size(); i++){
        std::cout<<"Endpoint "<<error_list[i].first<<" has in total "<<error_list[i].second<<" number of errors. \n";

    }
}