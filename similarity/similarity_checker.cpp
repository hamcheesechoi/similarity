#include <string>

class similarity_checker {
public:
	double get_length_score(const std::string& s1, const std::string& s2) {
		const std::size_t s1_length = s1.length();
		const std::size_t s2_length = s2.length();

		// Both empty -> maximal score
		if (s1_length == 0 && s2_length == 0) {
			return 60;
		}

		const std::size_t gap = (s1_length > s2_length) ? (s1_length - s2_length) : (s2_length - s1_length);
		const std::size_t min_length = std::min(s1_length, s2_length);

		// One is empty and the other is not -> minimal score
		if (min_length == 0) {
			return 0;
		}

		double gap_ratio = static_cast<double>(gap) / static_cast<double>(min_length);
		if (gap_ratio > 1.0) {
			gap_ratio = 1.0;
		}

		const double raw_score = (1.0 - gap_ratio) * 60.0;
		return raw_score;
	}

	double get_alpha_score(const std::string& s1, const std::string& s2) {
		const std::size_t s1_length = s1.length();
		const std::size_t s2_length = s2.length();
		// Both empty -> maximal score
		if (s1_length == 0 && s2_length == 0) {
			return 40;
		}

		int same_cnt = 0;
		for (std::size_t i = 0; i < std::min(s1_length, s2_length); ++i) {
			if (s1[i] == s2[i]) {
				++same_cnt;
			}
		}
		int total_cnt = s1_length + s2_length;
		return same_cnt / total_cnt * 40;
	}
};