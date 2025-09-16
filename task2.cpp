#include <iostream>
#include <string>
#include <vector>
#include <unistd.h>
#include <sys/wait.h>
#include <dirent.h>
#include <filesystem>
#include <fstream>
#include <sstream>

struct info {
    int requests;
    int errs;
    double avgtime;
};


void process(const std::string& filename) {
    const std::filesystem::path pth{"./log_files"};
    std::ifstream in (pth/filename);
    std::string fn;
    fn = filename.substr(0,4);
    fn += "_result.json";
    std::ofstream out (fn);
    std::string line;
    int rcount = 0;
    int errcount = 0;
    double timesum = 0;
    while (std::getline(in,line)) {
        std::stringstream ss (line);
        std::string err;
        std::string time;
        ss >> err;
        ss >> time;
        ++rcount;
        if (std::stoull(err) == 500) ++errcount;
        timesum += std::stod(time);
    }
    if (rcount != 0) timesum /= rcount;

    out << "{" << std::endl;
    out << "\"file\": " << "\"" << filename << "\"," << std::endl;
    out << "\"total_requests\": " << rcount << "," << std::endl;
    out << "\"http_500_errors\": " << errcount << ","<< std::endl;
    out << "\"avg_response_time\": " << timesum << std::endl;
    out << "}" << std::endl;
    in.close();
    out.close();
}

int main() {
    const std::filesystem::path pth{"./log_files"};
    DIR* directory = opendir("log_files");
    std::vector<std::string> files;
    for (const auto& entity : std::filesystem::directory_iterator(pth)) {
        if (entity.is_regular_file()) {
            std::string fn = entity.path().filename().string();
            std::string name = fn.substr(0,3);
            if (name == "log") {
                files.push_back(fn);
            }   
        }
    }

    for (int i = 0; i < files.size(); ++i) {
        pid_t pid = fork();
        if (pid == 0) {
            process(files[i]);
            return 0;
        }
    }
    for (int i = 0; i < files.size(); ++i) {
        wait(nullptr);
    }

    info prntinfo = {0,0,0.0};
    for (int i = 0; i < files.size(); ++i) {
        std::stringstream ss(files[i]);
        std::string fn;
        getline(ss, fn, '.');
        fn += "_result.json";
        std::ifstream in(fn);
        std::string line;
        getline(in,line);
        getline(in,line);
        getline(in,line, ':');
        std::string rq;
        getline(in, rq);
        int rcount = std::stoull(rq);
        getline(in,line, ':');
        std::string errors;
        getline(in, errors);
        int errcount = std::stoull(errors);
        getline(in,line, ':');
        std::string avgtime;
        getline(in, avgtime);
        double time = std::stold(avgtime);
        prntinfo.requests += rcount;
        prntinfo.errs += errcount;
        prntinfo.avgtime += time;
        in.close();
    }
    std::ofstream out("res.txt");
    prntinfo.avgtime /= files.size();
    out << "Aggregated Results: \n" << "Total requests: " << prntinfo.requests << std::endl << "Total 500 errors: " << prntinfo.errs << std::endl << "Global average response time: " << prntinfo.avgtime << std::endl;

}