#include <string>

class similarity_checker {
public:
	int get_length_score(std::string s1, std::string s2) {
		if (s1.length() == s2.length()) {
			return 60;
		}
		return 0;
	}
};