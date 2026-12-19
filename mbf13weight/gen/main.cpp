#include "mbf_stat.hpp"

#include <fstream>
#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <cstdlib>

const std::string DATA_DIR = "./data/";

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <currentLevel>" << std::endl;
        return 1;
    }

    int currentLevel = std::atoi(argv[1]);

    auto startTime = std::chrono::system_clock::now();
    std::cout << "Started at: " << std::chrono::system_clock::to_time_t(startTime) << std::endl;

    std::string outputFile = DATA_DIR + "mbf13weight_" + std::to_string(currentLevel + 1) + ".bin";
    std::ofstream fos(outputFile, std::ios::binary | std::ios::app);
    if (!fos) {
        std::cerr << "Failed to open output file." << std::endl;
        return 1;
    }

    if (currentLevel == 0) {
        MbfStat root;
        for (int bit : root.getMinCnf()) {
            MbfStat modified = MbfStat::copy(root);
            modified.flip(bit);
            std::vector<uint8_t> data = modified.toBytes();
            fos.write(reinterpret_cast<const char*>(data.data()), data.size());
        }
    } else {
        std::string inputFile = DATA_DIR + "mbf13weight_" + std::to_string(currentLevel) + ".out";
        std::ifstream fis(inputFile, std::ios::binary);
        if (!fis) {
            std::cerr << "Failed to open input file." << std::endl;
            return 1;
        }

        std::vector<uint8_t> buffer(currentLevel * 2);
        while (fis.read(reinterpret_cast<char*>(buffer.data()), buffer.size())) {
            MbfStat m = MbfStat::CreateFromBytes(buffer, currentLevel);
            for (int bit : m.getMinCnf()) {
                MbfStat modified = MbfStat::copy(m);
                modified.flip(bit);
                std::vector<uint8_t> data = modified.toBytes();
                fos.write(reinterpret_cast<const char*>(data.data()), data.size());
            }
        }
    }

    fos.close();
    auto endTime = std::chrono::system_clock::now();
    std::cout << "Finished at: " << std::chrono::system_clock::to_time_t(endTime) << std::endl;
    return 0;
}
