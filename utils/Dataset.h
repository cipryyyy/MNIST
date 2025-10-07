//
// Created by Andrea Cipriani on 21/9/25.
//

#ifndef JSON
#define  JSON
#include <iosfwd>
#include <sstream>
#include <iostream>
#include <fstream>
#include <string>
#include <utility>
#include <vector>

/*This is not a general JSON parser, it's just adapted for the MNIST dataset
 *It works in this way:
 *1. Read the whole file
 *2. Split it in chunks (raw 'pairs' of (vector, label))
 *3. Read the chunks and obtain a correct pair of vector and label
*/



class Dataset {
    std::string p;
public:
    explicit Dataset(std::string path) : p(std::move(path)) {}

    [[nodiscard]] std::pair<std::vector<double>, int> read(int index) const {
        std::ifstream file(p);
        if (!file.is_open()) {
            std::cerr << "Can't open file" << std::endl;
            return {{}, -1};
        }

        std::string line;
        int imageBlockCount = -1;                  // counts found "image" blocks
        std::vector<double> image;
        int label = -1;

        // Find the index-th "image" block
        while (std::getline(file, line)) {
            if (line.find("\"image\"") != std::string::npos) {
                ++imageBlockCount;
                if (imageBlockCount == index) {
                    // --- parse the image numbers (need exactly 784 values) ---
                    // If the '[' is on the same line, parse after it; otherwise start from next lines.
                    size_t bracketPos = line.find('[');
                    std::string chunk;
                    if (bracketPos != std::string::npos) {
                        chunk = line.substr(bracketPos + 1);
                    } else {
                        chunk.clear();
                    }

                    // Read lines and extract integers until we have 784 values
                    while (image.size() < 784) {
                        // Normalize chunk: replace non-digit (except sign) with spaces so stream >> int works
                        for (char &c : chunk) {
                            if (!(std::isdigit(static_cast<unsigned char>(c)) || c == '+' || c == '-' )) {
                                c = ' ';
                            }
                        }

                        std::istringstream iss(chunk);
                        int value;
                        while (iss >> value) {
                            image.push_back(static_cast<double>(value) / 255.0);
                            if (image.size() == 784) break;
                        }

                        if (image.size() == 784) break;
                        // read next line to continue parsing numbers
                        if (!std::getline(file, chunk)) break; // EOF (unexpected)
                    }

                    // --- find the corresponding label ---
                    while (std::getline(file, line)) {
                        if (line.find("\"label\"") != std::string::npos) {
                            // find first digit (or sign) in the line after colon
                            size_t p = 0;
                            while (p < line.size() && !std::isdigit(static_cast<unsigned char>(line[p])) && line[p] != '-' && line[p] != '+') ++p;
                            if (p < line.size()) {
                                size_t q = p;
                                while (q < line.size() && (std::isdigit(static_cast<unsigned char>(line[q])) || line[q] == '-' || line[q] == '+')) ++q;
                                try {
                                    label = std::stoi(line.substr(p, q - p));
                                } catch (...) {
                                    label = -1;
                                }
                            }
                            break;
                        }
                    }

                    break; // done with this sample
                }
            }
        }

        if (image.size() != 784) {
            std::cerr << "Warning: parsed image has " << image.size() << " values (expected 784)." << std::endl;
        }
        if (label == -1) {
            std::cerr << "Warning: label not found or could not be parsed for index " << index << "." << std::endl;
        }

        return {image, label};
    }
};

#endif // JSON