#include "gtest/gtest.h"
#include "similarity_checker.cpp"

class similarity_checker_fixture : public ::testing::Test {
public:
	similarity_checker sc;
};

TEST_F(similarity_checker_fixture, same_length) {
	std::string s1 = "ABC";
	std::string s2 = "ABC";
	EXPECT_EQ(sc.get_length_score(s1, s2), 60);
}
TEST_F(similarity_checker_fixture, zero_score) {
	std::string s1 = "ABC";
	std::string s2 = "A";
	EXPECT_EQ(sc.get_length_score(s1, s2), 0);
}
TEST_F(similarity_checker_fixture, half_score) {
	std::string s1 = "ABCDEF";
	std::string s2 = "ABAA";
	EXPECT_EQ(sc.get_length_score(s1, s2), 30);
}
TEST_F(similarity_checker_fixture, 15_score) {
	std::string s1 = "ABCDEFA";
	std::string s2 = "ABAA";
	EXPECT_EQ(sc.get_length_score(s1, s2), 15);
}
TEST_F(similarity_checker_fixture, alpha_empty_string) {
	std::string s1 = "ABCDEFA";
	std::string s2 = "";
	EXPECT_EQ(sc.get_alpha_score(s1, s2), 0);
}
TEST_F(similarity_checker_fixture, alpha_both_empty_string) {
	std::string s1 = "";
	std::string s2 = "";
	EXPECT_EQ(sc.get_alpha_score(s1, s2), 40);
}

int main() {
	testing::InitGoogleTest();
	return RUN_ALL_TESTS();
}