#ifndef RECCHECK
// For debugging
#include <iostream>
// For std::remove
#include <algorithm> 
#include <map>
#include <set>
#endif

#include "wordle.h"
#include "dict-eng.h"
using namespace std;


// Add prototypes of helper functions here
void helper(std::string curr, int pos, std::string floating,
            const std::set<std::string>& dict,
            std::set<std::string>& results);


// Definition of primary wordle function
std::set<std::string> wordle(
    const std::string& in,
    const std::string& floating,
    const std::set<std::string>& dict)
{
    // Add your code here
    std::set<std::string> results;
    helper(in, 0, floating, dict, results);
    return results;
}

// Define any helper functions here
void helper(std::string curr, int pos, std::string floating,
            const std::set<std::string>& dict,
            std::set<std::string>& results)
{
    if(pos == (int)curr.size()) {
        if(floating.empty() && dict.find(curr) != dict.end()) {
            results.insert(curr);
        }
        return;
    }

    if(curr[pos] != '-') {
        helper(curr, pos+1, floating, dict, results);
        return;
    }

    for(char c = 'a'; c <= 'z'; c++) {
        bool inFloating = false;
        for(char f : floating) {
            if(f == c) {
                inFloating = true;
                break;
            }
        }

        if(inFloating) {
            std::string newFloating = floating;
            for(size_t i = 0; i < newFloating.size(); i++) {
                if(newFloating[i] == c) {
                    newFloating.erase(i,1);
                    break;
                }
            }
            curr[pos] = c;
            helper(curr, pos+1, newFloating, dict, results);
        }
        else {
            int remaining = curr.size() - (pos+1);
            if((int)floating.size() <= remaining) {
                curr[pos] = c;
                helper(curr, pos+1, floating, dict, results);
            }
        }
    }
}
