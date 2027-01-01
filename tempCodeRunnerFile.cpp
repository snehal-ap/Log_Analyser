#include<fstream>
#include<iostream>
#include<vector>
#include<string>
#include<cstdio>
 
int main() {
std::ofstream out("big_test.log");
if(!out.is_open()) {
    std::cout<<"ERROR:COULD NOT CREATE big_test.log \n";
    return 1;
}
    std::vector<std::string> ips={"192.168.1.1", "10.0.0.5", 
                                "172.16.0.9","234.34.12.4","75.85.3.3"};
    std::vector<std::string> endpoints={"/home","/login","/profile","/checkout","/api/data","/search"};
    std::vector<int> statuses={200,200,200,200,200,200,404,401,500};                           
    char ts[32];
    for(int i=0;i<1000000;i++){
        std::string ip;
        if(i%50000<15){
            ip="203.84.122.32";
        }
        else {
            ip=ips[i%ips.size()];
        }

        std::string endpoint =endpoints[i%endpoints.size()];
        int status=statuses[i % statuses.size()];

        int second = (i / 2) % 60;
        int minute = (i / 120) % 60;
        int hour = (i / 7200) % 24;
        int day = 1 + (i / 172800);

        std::snprintf(ts,sizeof(ts), "%02d/Sep/2026:%02d:%02d:%02d +0530",day,hour,minute,second);

        out<<ip<<" - - ["<<ts<<"] \"GET "<<endpoint <<" HTTP/1.1\" "<<status<<" 512\n";
    }

    std::cout<<"generated big log sample file \n";
    return 0;
        


    }
