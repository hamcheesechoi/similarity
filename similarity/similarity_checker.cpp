#include <algorithm>
#include <string>

class similarity_checker {
public:
	double get_length_score(const std::string& s1, const std::string& s2) {
		const std::size_t len1 = s1.length();
		const std::size_t len2 = s2.length();

		if (len1 == 0 && len2 == 0) {
			return 60;
		}

		const std::size_t min_len = std::min(len1, len2);
		if (min_len == 0) {
			return 0;
		}

		const std::size_t gap = (len1 > len2) ? (len1 - len2) : (len2 - len1);
		const double gap_ratio = std::min(static_cast<double>(gap) / static_cast<double>(min_len), 1.0);
		return (1.0 - gap_ratio) * 60.0;
	}

	double get_alpha_score(const std::string& s1, const std::string& s2) {
		if (s1.empty() && s2.empty()) {
			return 40;
		}

		int freq1[26] = {0}, freq2[26] = {0};
		for (char c : s1) if ('A' <= c && c <= 'Z') ++freq1[c - 'A'];
		for (char c : s2) if ('A' <= c && c <= 'Z') ++freq2[c - 'A'];

		int same_cnt = 0, total_cnt = 0;
		for (int i = 0; i < 26; ++i) {
			if (freq1[i] > 0 || freq2[i] > 0) ++total_cnt;
			if (freq1[i] > 0 && freq2[i] > 0) ++same_cnt;
		}

		return same_cnt / total_cnt * 40;
	}

	double get_total_score(const std::string& s1, const std::string& s2) {
		return get_length_score(s1, s2) + get_alpha_score(s1, s2);
	}
};
