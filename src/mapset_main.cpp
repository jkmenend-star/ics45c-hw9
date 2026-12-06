#include <algorithm>
#include <cctype>
#include <fstream>
#include <iterator>
#include <string>

#include "map_array.hpp"
#include "set_list.hpp"

using namespace std;

string to_lowercase(const string& str) {
    string lower = str;
    transform(lower.begin(), lower.end(), lower.begin(),
              [](unsigned char c) { return tolower(c); });
    return lower;
}

SetList<string> load_stopwords(istream& stopwords) {
    SetList<string> words;
    for_each(istream_iterator<string>{stopwords}, istream_iterator<string>{},
             [&](const string& word) { words.insert(to_lowercase(word)); });
    return words;
}

MapArray<string, int> count_words(istream& document, SetList<string>& stopwords) {
    MapArray<string, int> counts;
    for_each(istream_iterator<string>{document}, istream_iterator<string>{},
             [&](const string& word) {
                 string lower = to_lowercase(word);
                 // skip stopwords
                 if (!stopwords.contains(lower))
                     ++counts[lower];
             });
    return counts;
}

void output_word_counts(MapArray<string, int>& word_counts, ostream& output) {
    for (const auto& [word, count] : word_counts)
        output << word << " " << count << "\n";
}

int main() {
    ifstream stopwords_file{"stopwords.txt"};
    ifstream document{"sample_doc.txt"};
    ofstream output{"frequency.txt"};

    auto stopwords = load_stopwords(stopwords_file);
    auto word_counts = count_words(document, stopwords);
    output_word_counts(word_counts, output);
    return 0;
}

