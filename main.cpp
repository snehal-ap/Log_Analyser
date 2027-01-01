#include <iostream>
#include <fstream>
#include<string>
#include<unordered_map>
#include<vector>
#include<algorithm>
#include<ctime>
#include<sstream>
#include<time.h>
#include<deque>
#include<chrono>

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

 long long parseTimestamp(const std::string ts){
    if(ts.size()<20) return -1;
    //16/Dec/2025:23:52:00 +0530
    int day = std::stoi(ts.substr(0, 2));          // "16"   -> 16
    std::string month_str = ts.substr(3, 3);       // "Dec"
    int year = std::stoi(ts.substr(7, 4));         // "2025" -> 2025
    int hour = std::stoi(ts.substr(12, 2));        // "23"   -> 23
    int minute = std::stoi(ts.substr(15, 2));      // "52"   -> 52
    int second = std::stoi(ts.substr(18, 2));      // "00"   -> 0

    //now converting months to its integer 0-11
    static const std::unordered_map<std::string,int> months={
        {"Jan", 0}, {"Feb", 1}, {"Mar", 2},  {"Apr", 3},
        {"May", 4}, {"Jun", 5}, {"Jul", 6},  {"Aug", 7},
        {"Sep", 8}, {"Oct", 9}, {"Nov", 10}, {"Dec", 11}
    };
    //as map is constant cannot use [] sp using .find()
    auto it=months.find(month_str);
    if(it==months.end()) return -1;
    int month= it->second;

    std::tm t{};

    t.tm_mday=day;
    t.tm_mon=month;
    t.tm_year=year-1900; //as tm counts years since 1900
    t.tm_hour=hour;
    t.tm_min = minute;
    t.tm_sec = second;

    t.tm_isdst=-1; //prevents dst from randomly shifting a timestamp by an hour.
    return static_cast<long long>(std::mktime(&t));

 }

 struct IPState {
    std::deque<long long> timestamps;
    bool in_burst =false;
 };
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
    std::unordered_map<std::string,IPState> ip_trackers;
    std::vector<std::string>alerts; //saves each burst message to print in summary at the end...

    int total_requests=0;
    auto start=std::chrono::high_resolution_clock::now();
    while(std::getline(file,line)){
        LogEntry entry;
    if(parseLine(line,entry)){
      status_counts[entry.status]++;
      if(entry.status>=400) {
        endpoint_errors[entry.endpoint]++;     
      }

      total_requests++;

      long long current_time=parseTimestamp(entry.timestamp);
      if(current_time !=-1) {
        IPState& state = ip_trackers[entry.ip];

        while(!state.timestamps.empty() && current_time-state.timestamps.front()>60){
            state.timestamps.pop_front();
        }
        state.timestamps.push_back(current_time);

        if(state.timestamps.size()>10 && !state.in_burst){
            alerts.push_back("BURST ALERT OF IP:"+entry.ip+"exceeded 10 requests in 60 seconds");
            state.in_burst=true;
        }

        else if(state.timestamps.size()<=10){
            state.in_burst=false;
        }
      }
    }
        // if(!line.empty()){
        //     total_requests++;
        // }
    } //while loop ended
    
    auto end =std::chrono::high_resolution_clock::now();
    double seconds_took=std::chrono::duration<double>(end-start).count();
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

    std::cout << "\nBurst Alerts (" << alerts.size() << "):\n";
    for (const auto& alert : alerts) {
    std::cout << alert << "\n";
    }

    std::cout<<"\nProcessed in"<<seconds_took<<" seconds\n";
    if(seconds_took>0){
        std::cout<<"Throughput: "<< static_cast<long long>(total_requests/seconds_took) <<"lines/sec\n";
    }

}