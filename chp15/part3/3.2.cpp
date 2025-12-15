#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <regex>

class FuzzyMatcher {
public:
    // Levenshtein distance using dynamic programming
    int levenshtein_distance(const std::string& s1, const std::string& s2) {
        size_t len1 = s1.size();
        size_t len2 = s2.size();
        std::vector<std::vector<int>> dp(len1 + 1, std::vector<int>(len2 + 1));

        for (size_t i = 0; i <= len1; ++i) dp[i][0] = i;
        for (size_t j = 0; j <= len2; ++j) dp[0][j] = j;

        for (size_t i = 1; i <= len1; ++i) {
            for (size_t j = 1; j <= len2; ++j) {
                int cost = (s1[i - 1] == s2[j - 1]) ? 0 : 1;
                dp[i][j] = std::min({
                    dp[i - 1][j] + 1,      // deletion
                    dp[i][j - 1] + 1,      // insertion
                    dp[i - 1][j - 1] + cost // substitution
                });
            }
        }
        return dp[len1][len2];
    }
    
    // Similarity ratio based on edit distance
    double similarity_ratio(const std::string& s1, const std::string& s2) {
        int dist = levenshtein_distance(s1, s2);
        int max_len = std::max(s1.size(), s2.size());
        if (max_len == 0) return 1.0;
        return 1.0 - static_cast<double>(dist) / max_len;
    }
    
    // Find candidates above threshold
    std::vector<std::string> find_similar(const std::string& query, 
                                          const std::vector<std::string>& candidates,
                                          double threshold = 0.6) {
        std::vector<std::string> results;
        for (const auto& candidate : candidates) {
            double sim = similarity_ratio(query, candidate);
            if (sim >= threshold) {
                results.push_back(candidate);
            }
        }
        return results;
    }
    
    // Pattern matching with '*' wildcard
    bool contains_pattern(const std::string& text, const std::string& pattern) {
        // Convert pattern to regex: replace * with ".*"
        std::string regex_pattern;
        for (char c : pattern) {
            if (c == '*') {
                regex_pattern += ".*";
            } else {
                // Escape regex special characters
                if (std::string(".^$|()[]{}+?\\").find(c) != std::string::npos) {
                    regex_pattern += '\\';
                }
                regex_pattern += c;
            }
        }
        std::regex re(regex_pattern);
        return std::regex_match(text, re);
    }
};

int main() {
    FuzzyMatcher matcher;
    
    std::cout << "Edit distance between 'kitten' and 'sitting': " 
              << matcher.levenshtein_distance("kitten", "sitting") << std::endl;
    
    std::cout << "Similarity ratio: " 
              << matcher.similarity_ratio("hello", "helo") << std::endl;
    
    std::vector<std::string> words = {"hello", "world", "help", "hero", "hell", "welcome"};
    auto similar = matcher.find_similar("hello", words, 0.6);
    
    std::cout << "Words similar to 'hello':" << std::endl;
    for (const auto& word : similar) {
        std::cout << "  " << word << " (similarity: " 
                  << matcher.similarity_ratio("hello", word) << ")" << std::endl;
    }
    
    // Test pattern matching
    std::cout << "\nPattern matching:" << std::endl;
    std::cout << "he*o matches hello: " 
              << (matcher.contains_pattern("hello", "he*o") ? "Yes" : "No") << std::endl;
    std::cout << "he*o matches world: " 
              << (matcher.contains_pattern("world", "he*o") ? "Yes" : "No") << std::endl;
    
    return 0;
}