
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstdint>
#include <cmath>
#include <boost/math/distributions/chi_squared.hpp>

using namespace std;

uint16_t length_hash(const string& word)
{
    return uint16_t(word.length());
}

uint16_t first_hash(const string& word)
{
    if(word.empty())
        return 0;

    return uint16_t(word[0]);
}

uint16_t additive_hash(const string& word)
{
    uint16_t hash = 0;

    for(char c : word)
        hash += uint16_t(c);

    return hash;
}

uint16_t remainder_hash(const string& word)
{
    uint16_t hash = 0;

    for(char c : word)
        hash = (hash + uint16_t(c)) % 65413;

    return hash;
}

uint16_t multiplicative_hash(const string& word)
{
    const double A = 0.6180339887498949;
    double hash = 0.0;

    for(char c : word)
    {
        hash = (hash * A + uint16_t(c));
        hash -= floor(hash);
    }

    return uint16_t(hash * 65536.0);
}

void test_hash(const vector<string>& words,
               uint16_t (*hash_function)(const string&),
               int m,
               const string& name)
{
    vector<int> v(m, 0);

    for(const string& word : words)
    {
        uint16_t hash = hash_function(word);
        v[hash]++;
    }

    double expected = double(words.size()) / m;
    double c2 = 0.0;

    for(int i = 0; i < m; i++)
    {
        double difference = expected - v[i];
        c2 += (difference * difference) / expected;
    }

    boost::math::chi_squared distribution(double(m - 1));

    double p = boost::math::cdf(distribution, c2);

    cout << name << ": p = " << p
         << ", good distribution = "
         << (1.0 - p) * 100.0 << "%" << endl;
}

int main()
{
    vector<string> words;

    ifstream file("/usr/share/dict/words");

    if(!file)
    {
        cerr << "Error opening dictionary file." << endl;
        return 1;
    }

    string word;

    while(getline(file, word))
        words.push_back(word);

    file.close();

    cout << "Number of words: " << words.size() << endl;
    cout << endl;

    test_hash(words, length_hash, 65536, "Length hash");

    test_hash(words, first_hash, 65536, "First character hash");

    test_hash(words, additive_hash, 65536, "Additive hash");

    test_hash(words, remainder_hash, 65413, "Remainder hash");

    test_hash(words, multiplicative_hash, 65536, "Multiplicative hash");

    return 0;
}
