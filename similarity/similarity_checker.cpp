#include <string>

class similarity_checker {
public:
	int get_length_score(std::string s1, std::string s2) {
		int s1_length = s1.length();
		int s2_length = s2.length();		
		int gap = abs(s1_length - s2_length);
		int min_length = std::min(s1_length, s2_length);
		double gap_by_min_length = (double)gap / min_length;
		if (gap_by_min_length > 1) {
			gap_by_min_length = 1.0;
		}
		return (1-gap_by_min_length) * 60;
	}
};