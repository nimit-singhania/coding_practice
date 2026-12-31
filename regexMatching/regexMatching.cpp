// Implement Regular Expression Matching.
// Ex 24.22, Elements of Programming Interviews.
//
// Implement regexp matching for following patterns:
// ^: match a pattern at the beginning of the string.
// $: match a pattern at the end of the string.
// .: wild character
// *: repeat the previous character 0 or more times.
// a-zA-Z0-9: match actual character.
//
//
// Algorithm:
// The pattern can be assumed to be correct (i.e. character ^ appear at the beginning of the pattern, and a star is preceded by . or an actual character.)
// Given this, the patterns ^, $ can be used as a signal to match at the beginning or end.
// The wild character is matched with an arbitrary character.
// With the * character, we have two possibilities:
//   - match the current character and repeat.
//   - match the remaining pattern and end match with star.
//   This would lead to a recursion in the matching, any of which would lead to a successful match.

#include <string>
#include <iostream>

using namespace std;

bool regexpMatch(string pattern, string s, bool matchStart = true, bool matchEnd = true) {
	if (!matchStart) {
		// Check match at the later part of the string.
		if (regexpMatch(pattern, s.substr(1), matchStart, matchEnd)) {
			return true;
		}
	}

	if (matchEnd) {
		// check match at the end.
		if (pattern.empty() && !s.empty()) {
			// string not matched to the end.
			return false;
		}
	}

	if (!pattern.empty() && s.empty()) {
		// string could not be completely matched.
		return false;
	}

	if (pattern.empty()) {
		if (!matchEnd && !s.empty()) {
			return true;
		}
	}

	char currP = pattern[0];
	bool isKleeneStar = pattern.size() > 1 && pattern[1] == '*';

	if (isKleeneStar) {
	}
	else {
		pattern = pattern.substr(1);
	}

	if (!isKleeneStar) {
		if (currP != s[0]) {
			return false; // match not found.
		}
		return regexpMatch(pattern, s.substr(1), true, matchEnd);
	}

	// Kleene star match.
	bool matchFound = false;
	if (currP == s[0]) {
		matchFound = matchFound || regexpMatch(pattern, s.substr(1), true, matchEnd);
	}
	matchFound = matchFound || regexpMatch(pattern.substr(2), s.substr(1), true, matchEnd);


	return matchFound;
}


int main(int argc, char** argv) {
	string pattern = "^aW*9";

	string s1 = "aWWW9aasdd";
	string s2 = "aWWW8aasdd";

	bool matchStart = false;
	if (pattern[0] = '^') {
		matchStart = true;
		pattern = pattern.substr(1);
	}

	bool matchEnd = false;
	if (pattern[pattern.size() - 1] == "$") {
		matchEnd = true;
		pattern = pattern.substr(0, pattern.size() - 1);
	}

	std::cout << "Regular expression match for s1: " <<  regexpMatch(pattern, s1, matchStart, matchEnd) << std::endl;
	std::cout << "Regular expression match for s2: " <<  regexpMatch(pattern, s2, matchStart, matchEnd) << std::endl;
	return 0;
}
