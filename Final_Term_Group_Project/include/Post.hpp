#ifndef POST_HPP
#define POST_HPP

#include "DynamicArray.hpp"
#include <cctype>
#include <string>

/**
 * Core Post entity used across scheduling, feed sorting, and hashtag indexing.
 */
struct Post {
    int id;
    std::string author;
    std::string body;
    DynamicArray<std::string> hashtags;
    int engagement;
    long long timestamp;

    Post() : id(0), engagement(0), timestamp(0) {}

    Post(int postId,
         const std::string& postAuthor,
         const std::string& postBody,
         const DynamicArray<std::string>& postTags,
         int postEngagement,
         long long postTimestamp)
        : id(postId),
          author(postAuthor),
          body(postBody),
          hashtags(postTags),
          engagement(postEngagement),
          timestamp(postTimestamp) {}
};

inline std::string toLowerStr(const std::string& s) {
    std::string out = s;
    for (size_t i = 0; i < out.size(); ++i) {
        out[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(out[i])));
    }
    return out;
}

inline std::string trimStr(const std::string& s) {
    size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) {
        ++start;
    }
    size_t end = s.size();
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) {
        --end;
    }
    return s.substr(start, end - start);
}

/**
 * Normalizes a hashtag (strips leading '#', lowercases, keeps alphanumeric and '_').
 */
inline std::string normalizeHashtag(const std::string& raw) {
    std::string cleaned;
    size_t start = 0;
    while (start < raw.size() && (raw[start] == '#' || std::isspace(static_cast<unsigned char>(raw[start])))) {
        ++start;
    }
    for (size_t i = start; i < raw.size(); ++i) {
        unsigned char ch = static_cast<unsigned char>(raw[i]);
        if (std::isalnum(ch) || ch == '_') {
            cleaned.push_back(static_cast<char>(std::tolower(ch)));
        }
    }
    return cleaned;
}

inline bool containsTag(const DynamicArray<std::string>& tags, const std::string& tag) {
    for (int i = 0; i < tags.size(); ++i) {
        if (tags[i] == tag) {
            return true;
        }
    }
    return false;
}

/**
 * Parses #hashtags from post body text, normalizes to lowercase, and deduplicates.
 */
inline DynamicArray<std::string> extractHashtagsFromBody(const std::string& body) {
    DynamicArray<std::string> result;
    size_t i = 0;
    while (i < body.size()) {
        if (body[i] == '#') {
            size_t j = i + 1;
            std::string raw;
            while (j < body.size()) {
                unsigned char ch = static_cast<unsigned char>(body[j]);
                if (std::isalnum(ch) || ch == '_') {
                    raw.push_back(static_cast<char>(std::tolower(ch)));
                    ++j;
                } else {
                    break;
                }
            }
            if (!raw.empty() && !containsTag(result, raw)) {
                result.push_back(raw);
            }
            i = j;
        } else {
            ++i;
        }
    }
    return result;
}

/**
 * Parses space/comma/semicolon-separated hashtags and deduplicates them.
 */
inline DynamicArray<std::string> parseHashtagList(const std::string& text) {
    DynamicArray<std::string> result;
    std::string token;
    for (size_t i = 0; i <= text.size(); ++i) {
        if (i == text.size() || text[i] == ' ' || text[i] == ',' || text[i] == ';' || text[i] == '\t') {
            std::string norm = normalizeHashtag(token);
            if (!norm.empty() && !containsTag(result, norm)) {
                result.push_back(norm);
            }
            token.clear();
        } else {
            token.push_back(text[i]);
        }
    }
    return result;
}

inline std::string joinHashtags(const DynamicArray<std::string>& tags, const std::string& sep = ";") {
    std::string out;
    for (int i = 0; i < tags.size(); ++i) {
        if (i > 0) {
            out += sep;
        }
        out += tags[i];
    }
    return out;
}

#endif // POST_HPP
