#include <iostream>
#include <vector>
#include <fstream>
#include <ranges>
#include <map>
#include <algorithm>
#include "XString.h"
using namespace std;

extern bool lookup;

int main(void)
{
	ifstream in{ "Frankenstein.txt" };
	vector<XString>  Frank{ istream_iterator<XString>{in}, {} };

	//1
	lookup = true;
	(Frank.end() - 1)->show();
	Frank[75040].show();
	lookup = false;

	cout << "총 글자 수: " << Frank.size() << endl;
	cout << "Frank 용량: " << Frank.capacity() << endl;

	cout << "================================" << endl;

	//2
	map<XString, int> wordCount;
	for (const auto& word : Frank)
		++wordCount[word];

	multimap<int, XString> countWord;
	for (const auto& [word, count] : wordCount)
		countWord.insert({count, word});

	cout << "단어 : 사용 횟수" << endl;
	for (const auto& [count, word] : countWord |views::reverse | views::take(5))
		cout << word << " : " << count << endl;

	cout << "================================" << endl;

	//3
	ifstream in2{ "단어들.txt" };
	vector<XString>  words{ istream_iterator<XString>{ in2 }, {} };
	vector<XString> noneWords;

	for (const auto& word : words) {
		if( find(Frank.begin(), Frank.end(), word) == Frank.end())
			noneWords.emplace_back(word);
	}
	sort(noneWords.begin(), noneWords.end());
	auto last = unique(noneWords.begin(), noneWords.end());
	noneWords.erase(last, noneWords.end());
	cout << "없는 단어 수: " << noneWords.size() << endl;

	ofstream out{ "없는 단어들.txt" };
	for (const auto& word : noneWords)
		out << word << endl;
	cout << "없는 단어들.txt에 저장 완료" << endl;
}