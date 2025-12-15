#include <iostream>
#include <string>
#include <sstream>

class StringCompressor {
public:
    std::string run_length_encode(const std::string& input) {
        if (input.empty()) return "";

        std::ostringstream encoded;
        int count = 1;

        for (size_t i = 1; i <= input.size(); ++i) {
            if (i < input.size() && input[i] == input[i - 1]) {
                count++;
            } else {
                encoded << input[i - 1] << count;
                count = 1;
            }
        }

        std::string result = encoded.str();
        // Optional: return original if encoding is not shorter
        return (result.size() < input.size()) ? result : input;
    }
    
    std::string run_length_decode(const std::string& encoded) {
        std::ostringstream decoded;
        for (size_t i = 0; i < encoded.size();) {
            char ch = encoded[i++];
            std::string num;
            while (i < encoded.size() && std::isdigit(encoded[i])) {
                num += encoded[i++];
            }
            int count = std::stoi(num);
            decoded << std::string(count, ch);
        }
        return decoded.str();
    }
    
    std::string remove_duplicates(const std::string& input) {
        if (input.empty()) return "";
        std::ostringstream result;
        result << input[0];
        for (size_t i = 1; i < input.size(); ++i) {
            if (input[i] != input[i - 1]) {
                result << input[i];
            }
        }
        return result.str();
    }
};

int main() {
    StringCompressor compressor;
    
    std::string test1 = "aaabbbccc";
    std::string test2 = "abcdef";
    std::string test3 = "aabbcc";
    
    std::cout << "Original: " << test1 << std::endl;
    std::string encoded1 = compressor.run_length_encode(test1);
    std::cout << "Encoded: " << encoded1 << std::endl;
    std::cout << "Decoded: " << compressor.run_length_decode(encoded1) << std::endl;
    
    std::cout << "\nDuplicate removal:" << std::endl;
    std::cout << test1 << " -> " << compressor.remove_duplicates(test1) << std::endl;
    std::cout << "abccba -> " << compressor.remove_duplicates("abccba") << std::endl;
    
    return 0;
}