#include <string>

class similarity_checker {
public:
	int get_length_score(const std::string& s1, const std::string& s2) {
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
		return static_cast<int>(raw_score + 0.5); // 반올림하여 정수 반환
	}
};