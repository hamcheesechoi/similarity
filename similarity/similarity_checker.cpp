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
		{
			int freq1[26] = {0}, freq2[26] = {0};
			for (char c : s1) if ('A' <= c && c <= 'Z') ++freq1[c - 'A'];
			for (char c : s2) if ('A' <= c && c <= 'Z') ++freq2[c - 'A'];
			for (int i = 0; i < 26; ++i) if (freq1[i] > 0 && freq2[i] > 0) ++same_cnt;
		}

		int total_cnt = 0;
		int alpha_cnt[26] = { 0 };
		for (std::size_t i = 0; i < s1_length; i++) {
			alpha_cnt[s1[i] - 'A']++;
		}
		for (std::size_t j = 0; j < s2_length; j++) {
			alpha_cnt[s2[j] - 'A']++;
		}
		for (int i = 0; i < 26; i++) {
			if (alpha_cnt[i] > 0) {
				total_cnt++;
			}
		}
		return same_cnt / total_cnt * 40;
	}
};