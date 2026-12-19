// external_sort.cpp
#include <iostream>
#include <fstream>
#include <vector>
#include <array>
#include <queue>
#include <string>
#include <set>
#include <cstdio>
#include <cstdlib>
#include <algorithm>
#include <filesystem>

namespace fs = std::filesystem;

constexpr size_t MAX_RAM_BYTES = size_t(1) << 32; // 4 GB default

using Record = std::vector<short>;

struct RecordCompare {
    bool operator()(const std::pair<Record, size_t>& a, const std::pair<Record, size_t>& b) const {
        return a.first > b.first; // min-heap
    }
};

std::string make_temp_filename(size_t index) {
    return "temp_chunk_" + std::to_string(index) + ".bin";
}

void phase1_chunk_and_sort(const std::string& input_file, size_t record_size_shorts, std::vector<std::string>& temp_files) {
    size_t record_size_bytes = record_size_shorts * sizeof(short);
    size_t records_per_chunk = MAX_RAM_BYTES / record_size_bytes;

    std::ifstream in(input_file, std::ios::binary);
    if (!in) throw std::runtime_error("Failed to open input file");

    size_t chunk_index = 0;
    while (in) {
        std::set<Record> unique_records;
        for (size_t i = 0; i < records_per_chunk && in; ++i) {
            Record record(record_size_shorts);
            in.read(reinterpret_cast<char*>(record.data()), record_size_bytes);
            if (in.gcount() == record_size_bytes) {
                unique_records.insert(std::move(record));
            }
        }
        if (unique_records.empty()) break;

        std::string temp_name = make_temp_filename(chunk_index++);
        temp_files.push_back(temp_name);
        std::ofstream out(temp_name, std::ios::binary);
        for (const auto& record : unique_records) {
            out.write(reinterpret_cast<const char*>(record.data()), record_size_bytes);
        }
    }
}

void merge_chunks(const std::vector<std::string>& input_files, const std::string& output_file, size_t record_size_shorts, size_t max_open_files) {
    size_t record_size_bytes = record_size_shorts * sizeof(short);
    std::vector<std::string> current_files = input_files;
    size_t round = 0;

    while (current_files.size() > 1) {
        std::vector<std::string> next_round_files;
        for (size_t i = 0; i < current_files.size(); i += max_open_files) {
            size_t end = std::min(i + max_open_files, current_files.size());
            std::vector<std::ifstream> inputs;
            std::priority_queue<std::pair<Record, size_t>, std::vector<std::pair<Record, size_t>>, RecordCompare> min_heap;
            std::vector<bool> finished(end - i, false);
            std::vector<Record> buffers(end - i);

            // Open files and read initial records
            for (size_t j = i; j < end; ++j) {
                inputs.emplace_back(current_files[j], std::ios::binary);
                if (inputs.back()) {
                    Record r(record_size_shorts);
                    inputs.back().read(reinterpret_cast<char*>(r.data()), record_size_bytes);
                    if (inputs.back().gcount() == record_size_bytes) {
                        buffers[j - i] = r;
                        min_heap.emplace(r, j - i);
                    } else {
                        finished[j - i] = true;
                    }
                }
            }

            std::string temp_output = (current_files.size() <= max_open_files && end == current_files.size()) ? output_file : make_temp_filename(round++) + "_merged.bin";
            next_round_files.push_back(temp_output);
            std::ofstream out(temp_output, std::ios::binary);
            Record last_written;
            bool has_last = false;

            while (!min_heap.empty()) {
                auto [rec, idx] = min_heap.top();
                min_heap.pop();

                if (!has_last || rec != last_written) {
                    out.write(reinterpret_cast<char*>(rec.data()), record_size_bytes);
                    last_written = rec;
                    has_last = true;
                }

                if (!finished[idx]) {
                    Record next_rec(record_size_shorts);
                    inputs[idx].read(reinterpret_cast<char*>(next_rec.data()), record_size_bytes);
                    if (inputs[idx].gcount() == record_size_bytes) {
                        min_heap.emplace(next_rec, idx);
                    } else {
                        finished[idx] = true;
                    }
                }
            }

            for (auto& f : inputs) f.close();
        }

        // Remove intermediate files
        for (const auto& f : current_files) {
            if (f != output_file && fs::exists(f)) fs::remove(f);
        }

        current_files = std::move(next_round_files);
    }

    if (current_files.size() == 1 && current_files[0] != output_file) {
        fs::rename(current_files[0], output_file);
    }
}

int main(int argc, char* argv[]) {
    if (argc < 5) {
        std::cerr << "Usage: " << argv[0] << " <input_file> <output_file> <record_size_shorts> <max_open_files>" << std::endl;
        return 1;
    }

    std::string input_file = argv[1];
    std::string output_file = argv[2];
    size_t record_size_shorts = std::stoul(argv[3]);
    size_t max_open_files = std::stoul(argv[4]);

    try {
        std::vector<std::string> temp_files;
        phase1_chunk_and_sort(input_file, record_size_shorts, temp_files);
        merge_chunks(temp_files, output_file, record_size_shorts, max_open_files);
        std::cout << "Sorting completed." << std::endl;
    } catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << std::endl;
        return 1;
    }

    return 0;
}
