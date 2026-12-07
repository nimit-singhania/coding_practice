// Compute a small hitting set that has a
// non-intersection with given sets of elements.
// i.e. find small H, so that
//   H insersect S_i != empty, where 0 <= i <= n, and
//   S_i, 0 <= i <= n, is a set of elements.
// Example: Consider sets: {2, 3}, {2, 5}. Here H = {3, 5} is a hitting set
//   since it has non-empty intersection with both {2, 3} and {2, 5}. It is
//   not the smallest, infact the smallest H = {2} consisting of a single
//   element.


// A minimal hitting set is such that no subset of the set is also a
// hitting set. For example, the set {2, 5} is not minimal, since the subset
// {2} is also a hitting set, whereas {3, 5} is a minimal hitting set.

// We use the following algorithm to compute a small hitting set for a given
// problem:
// (1) Select sets of elements such that it is not a superset of another set
//     in the given input.
// (2) Find the highest frequency element and add it to the hitting set, repeat
//     until all sets are covered.


#include <algorithm>
#include <iostream>
#include <set>
#include <vector>

std::vector<std::set<int>> removeSuperSets(std::vector<std::set<int>>& S) {
	// Sort S by size, so we only compare sets with sets of smaller sizes.
	std::sort(S.begin(), S.end(), [](const std::set<int>& a,
					 const std::set<int>& b) {
			return a.size() < b.size();
			});

	std::vector<std::set<int>> res;

	for (int i = 0; i < S.size(); i++) {
		// Compare S[i] with all distinct sets in res.
		bool isSuperSetGlobal = false;
		for (auto& s : res) {
			// is S[i] a super set of s?
			bool isSuperSet = true;
			for (auto a : s ) {
				if (S[i].find(a) == S[i].end()) {
					isSuperSet = false;
					break;
				}
			}
			if (isSuperSet) {
				isSuperSetGlobal = true;
				break;
			}
		}
		if (!isSuperSetGlobal) {
			res.push_back(S[i]);
		}
	}
	return res;
}

int highestFrequencyElement(std::vector<std::set<int>>& S) {
	// Collect the set of all elements.
	std::set<int> allElements;
	for (auto& s : S) {
		for (auto a : s) {
			allElements.insert(a);
		}
	}

	int max_freq = 0;
	char max_freq_elem;
	for (auto a : allElements) {
		int freq = 0;
		for (auto& s : S) {
			if (s.find(a) != s.end()) freq++;
		}
		if (freq >= max_freq) {
			max_freq = freq;
			max_freq_elem = a;
		}
	}
	return max_freq_elem;
}

std::vector<std::set<int>> removeIntersectingSets(
		int elem, std::vector<std::set<int>>& S) {
	std::vector<std::set<int>> res;
	for (auto& s : S) {
		if (s.find(elem) == s.end()) {
			res.push_back(s);
		}
	}
	return res;
}

std::set<int> computeMinimalHittingSet(std::vector<std::set<int>> S) {
	auto noSuperSetS = removeSuperSets(S);

	std::set<int> H;
	auto tmp  = noSuperSetS;
	while (tmp.size() > 0) {
		int h = highestFrequencyElement(tmp);
		H.insert(h);
		tmp = removeIntersectingSets(h, tmp);
	}
	return H;
}

int main() {
	auto H1 = computeMinimalHittingSet({{2, 3}, {2, 5}});

	std::cout << "Minimal hitting set {2, 3}, {2, 5}: ";
	for (auto a : H1) {
		std::cout << a << ", ";
	}
	std::cout << std::endl;

	// Example from A Theory of Diagnosis From First Principles, R. Rieter
	auto H2 = computeMinimalHittingSet({{2,4,5}, {1,2,3}, {1,3,5}, {2, 4, 6}, {2,4}, {2, 3,5}, {1,6}});

	std::cout << "Minimal Hitting set for {{2,4,5}, {1,2,3}, {1,3,5}, {2, 4, 6}, {2,4}, {2, 3,5}, {1,6}} : ";
	for (auto a : H2) {
		std::cout << a << ", ";
	}
	std::cout << std::endl;

	return 0;
}
