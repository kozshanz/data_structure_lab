#ifndef CSV_STORAGE_HPP
#define CSV_STORAGE_HPP

#include "DynamicArray.hpp"
#include "Post.hpp"
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <string>

namespace csv {

inline std::string escapeField(const std::string& field) {
    bool needsQuotes = false;
    for (size_t i = 0; i < field.size(); ++i) {
        if (field[i] == ',' || field[i] == '"' || field[i] == '\n' || field[i] == '\r') {
            needsQuotes = true;
            break;
        }
    }
    if (!needsQuotes) {
        return field;
    }
    std::string out = "\"";
    for (size_t i = 0; i < field.size(); ++i) {
        if (field[i] == '"') {
            out += "\"\"";
        } else {
            out.push_back(field[i]);
        }
    }
    out.push_back('"');
    return out;
}

inline DynamicArray<std::string> parseCsvLine(const std::string& line) {
    DynamicArray<std::string> fields;
    std::string current;
    bool inQuotes = false;

    for (size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (inQuotes) {
            if (ch == '"') {
                if (i + 1 < line.size() && line[i + 1] == '"') {
                    current.push_back('"');
                    ++i;
                } else {
                    inQuotes = false;
                }
            } else {
                current.push_back(ch);
            }
        } else {
            if (ch == '"') {
                inQuotes = true;
            } else if (ch == ',') {
                fields.push_back(current);
                current.clear();
            } else if (ch != '\r') {
                current.push_back(ch);
            }
        }
    }
    fields.push_back(current);
    return fields;
}

inline bool fileExists(const std::string& filename) {
    std::ifstream ifs(filename.c_str());
    return ifs.good();
}

inline bool writePostsCsv(const std::string& filename, const DynamicArray<Post>& posts) {
    std::ofstream ofs(filename.c_str());
    if (!ofs.is_open()) {
        return false;
    }
    ofs << "id,author,body,hashtags,engagement,timestamp\n";
    for (int i = 0; i < posts.size(); ++i) {
        const Post& p = posts[i];
        ofs << p.id << ","
            << escapeField(p.author) << ","
            << escapeField(p.body) << ","
            << escapeField(joinHashtags(p.hashtags, ";")) << ","
            << p.engagement << ","
            << p.timestamp << "\n";
    }
    return ofs.good();
}

inline bool loadPostsCsv(const std::string& filename, DynamicArray<Post>& outPosts) {
    outPosts.clear();
    std::ifstream ifs(filename.c_str());
    if (!ifs.is_open()) {
        return false;
    }

    std::string line;
    bool firstLine = true;
    while (std::getline(ifs, line)) {
        if (trimStr(line).empty()) {
            continue;
        }
        if (firstLine) {
            firstLine = false;
            if (line.find("id,author") == 0) {
                continue;
            }
        }
        DynamicArray<std::string> fields = parseCsvLine(line);
        if (fields.size() < 6) {
            continue;
        }

        Post p;
        p.id = std::atoi(fields[0].c_str());
        p.author = fields[1];
        p.body = fields[2];
        p.hashtags = parseHashtagList(fields[3]);
        // Also merge any #tags found in body
        DynamicArray<std::string> bodyTags = extractHashtagsFromBody(p.body);
        for (int i = 0; i < bodyTags.size(); ++i) {
            if (!containsTag(p.hashtags, bodyTags[i])) {
                p.hashtags.push_back(bodyTags[i]);
            }
        }
        p.engagement = std::atoi(fields[4].c_str());
        p.timestamp = std::atoll(fields[5].c_str());
        outPosts.push_back(p);
    }
    return true;
}

inline void createDefaultScheduledCsv(const std::string& filename) {
    DynamicArray<Post> sample;
    // Out-of-order timestamps to demonstrate Min-Heap priority ordering
    sample.push_back(Post(101, "Ayesha_AI", "Exploring #NeuralNetworks and #DeepLearning optimizations for edge devices.", parseHashtagList("neuralnetworks;deeplearning;ai"), 0, 1180));
    sample.push_back(Post(102, "Bilal_Dev", "Implementing a lock-free queue in #Cpp17 for #Systems programming!", parseHashtagList("cpp17;systems;dsa"), 0, 1020));
    sample.push_back(Post(103, "Zara_Data", "Top 5 #DataScience visualization tips using #Python and #Analytics.", parseHashtagList("datascience;python;analytics"), 0, 1250));
    sample.push_back(Post(104, "Hamza_Sec", "Why #ZeroTrust architecture matters in modern #CloudSecurity.", parseHashtagList("zerotrust;cloudsecurity;cybersecurity"), 0, 1010));
    sample.push_back(Post(105, "Sana_DSA", "Binary #Heaps and #PriorityQueues make scheduling O(log n)!", parseHashtagList("heaps;priorityqueues;dsa"), 0, 1090));
    sample.push_back(Post(106, "Omar_ML", "Benchmarking #Transformers vs #RNNs on sequence tasks. #AI", parseHashtagList("transformers;rnns;ai"), 0, 1340));
    sample.push_back(Post(107, "Nadia_UX", "Clean #CLI design principles for developer #Productivity tools.", parseHashtagList("cli;productivity;cpp17"), 0, 1045));
    sample.push_back(Post(108, "Tariq_Cloud", "Scaling #Microservices with #Kubernetes and #DevOps pipelines.", parseHashtagList("microservices;kubernetes;devops"), 0, 1210));
    sample.push_back(Post(109, "Hira_Web", "Understanding #HashMaps and separate chaining collisions. #DSA", parseHashtagList("hashmaps;dsa;algorithms"), 0, 1065));
    sample.push_back(Post(110, "Usman_AI", "Building #GenerativeAI agents with structured #Algorithms.", parseHashtagList("generativeai;algorithms;ai"), 0, 1400));
    writePostsCsv(filename, sample);
}

inline void createDefaultPublishedCsv(const std::string& filename) {
    DynamicArray<Post> sample;
    sample.push_back(Post(1, "Ayesha_AI", "Welcome to our #AI and #MachineLearning study group!", parseHashtagList("ai;machinelearning"), 342, 820));
    sample.push_back(Post(2, "Bilal_Dev", "Why #Cpp17 remains king for low-latency #Systems.", parseHashtagList("cpp17;systems"), 518, 860));
    sample.push_back(Post(3, "Sana_DSA", "Visualizing #MergeSort divide-and-conquer in #DSA lab.", parseHashtagList("mergesort;dsa;algorithms"), 410, 895));
    sample.push_back(Post(4, "Zara_Data", "Cleaning messy #CSV datasets before #Analytics modeling.", parseHashtagList("csv;analytics;datascience"), 275, 910));
    sample.push_back(Post(5, "Omar_ML", "Fine-tuning #AI models on custom #Python benchmarks.", parseHashtagList("ai;python;machinelearning"), 629, 940));
    sample.push_back(Post(6, "Hira_Web", "Why O(1) #HashMaps power real-time #Hashtag trending engines.", parseHashtagList("hashmaps;hashtag;dsa"), 490, 965));
    sample.push_back(Post(7, "Hamza_Sec", "Securing #DevOps CI/CD pipelines against supply-chain attacks.", parseHashtagList("devops;cybersecurity"), 198, 980));
    writePostsCsv(filename, sample);
}

inline void ensureSampleDatasets(const std::string& scheduledFile, const std::string& publishedFile) {
    if (!fileExists(scheduledFile)) {
        createDefaultScheduledCsv(scheduledFile);
    }
    if (!fileExists(publishedFile)) {
        createDefaultPublishedCsv(publishedFile);
    }
}

} // namespace csv

#endif // CSV_STORAGE_HPP
