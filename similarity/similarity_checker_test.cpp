#include "gtest/gtest.h"
#include "similarity_checker.cpp"

class similarity_checker_fixture : public ::testing::Test {
public:
	similarity_checker sc;
};

// --- get_length_score ---

TEST_F(similarity_checker_fixture, length_both_empty) {
	EXPECT_EQ(sc.get_length_score("", ""), 60);
}
TEST_F(similarity_checker_fixture, length_one_empty) {
	EXPECT_EQ(sc.get_length_score("ABC", ""), 0);
	EXPECT_EQ(sc.get_length_score("", "ABC"), 0);
}
TEST_F(similarity_checker_fixture, length_same_length) {
	EXPECT_EQ(sc.get_length_score("ABC", "ABC"), 60);
}
TEST_F(similarity_checker_fixture, length_same_length_diff_content) {
	EXPECT_EQ(sc.get_length_score("ABC", "XYZ"), 60);
}
TEST_F(similarity_checker_fixture, length_zero_score) {
	EXPECT_EQ(sc.get_length_score("ABC", "A"), 0);
}
TEST_F(similarity_checker_fixture, length_half_score) {
	EXPECT_EQ(sc.get_length_score("ABCDEF", "ABAA"), 30);
}
TEST_F(similarity_checker_fixture, length_15_score) {
	EXPECT_EQ(sc.get_length_score("ABCDEFA", "ABAA"), 15);
}

// --- get_alpha_score ---

TEST_F(similarity_checker_fixture, alpha_both_empty) {
	EXPECT_EQ(sc.get_alpha_score("", ""), 40);
}
TEST_F(similarity_checker_fixture, alpha_s1_empty) {
	EXPECT_EQ(sc.get_alpha_score("", "ABC"), 0);
}
TEST_F(similarity_checker_fixture, alpha_s2_empty) {
	EXPECT_EQ(sc.get_alpha_score("ABCDEFA", ""), 0);
}
TEST_F(similarity_checker_fixture, alpha_single_char_same) {
	EXPECT_EQ(sc.get_alpha_score("A", "A"), 40);
}
TEST_F(similarity_checker_fixture, alpha_same_content) {
	EXPECT_EQ(sc.get_alpha_score("ABC", "ABC"), 40);
}
TEST_F(similarity_checker_fixture, alpha_ASD_DSA) {
	EXPECT_EQ(sc.get_alpha_score("ASD", "DSA"), 40);
}
TEST_F(similarity_checker_fixture, alpha_AAABB_BA) {
	EXPECT_EQ(sc.get_alpha_score("AAABB", "BA"), 40);
}
TEST_F(similarity_checker_fixture, alpha_A_BB) {
	EXPECT_EQ(sc.get_alpha_score("A", "BB"), 0);
}
TEST_F(similarity_checker_fixture, alpha_AA_AAE) {
	EXPECT_EQ(sc.get_alpha_score("AA", "AAE"), 0);
}
TEST_F(similarity_checker_fixture, alpha_partial_overlap) {
	// same_cnt=2(A,B), total_cnt=4(A,B,C,D) -> 2/4=0(int) -> 0
	EXPECT_EQ(sc.get_alpha_score("ABC", "ABD"), 0);
}

// --- get_total_score (0~100) ---

TEST_F(similarity_checker_fixture, total_score_0_one_empty) {
	// length=0(min_len==0), alpha=0(same_cnt=0)
	EXPECT_EQ(sc.get_total_score("", "ABC"), 0);
	EXPECT_EQ(sc.get_total_score("ABC", ""), 0);
}
TEST_F(similarity_checker_fixture, total_score_0_no_common_char) {
	// length=0(gap_ratio>=1), alpha=0(same_cnt=0)
	EXPECT_EQ(sc.get_total_score("A", "BB"), 0);
}

TEST_F(similarity_checker_fixture, total_score_70) {
	// "AA" vs "AAA": length=30(gap=1,min=2,ratio=0.5), alpha=40(A 공통, same=1,total=1)
	EXPECT_EQ(sc.get_total_score("AA", "AAA"), 70);
}

TEST_F(similarity_checker_fixture, total_score_60) {
	// "ABC" vs "DEF": length=60(gap=0), alpha=0(공통 문자 없음)
	EXPECT_EQ(sc.get_total_score("ABC", "DEF"), 60);
}

TEST_F(similarity_checker_fixture, total_score_40) {
	// "AAABB" vs "BA": length=0(gap=3,min=2,ratio=1.5), alpha=40(A,B 공통)
	EXPECT_EQ(sc.get_total_score("AAABB", "BA"), 40);
}

TEST_F(similarity_checker_fixture, total_score_30) {
	// "ABCDEF" vs "ABAA": length=30(gap=2,min=4,ratio=0.5), alpha=0(same_cnt=2,total=6)
	EXPECT_EQ(sc.get_total_score("ABCDEF", "ABAA"), 30);
}

TEST_F(similarity_checker_fixture, total_score_15) {
	// "ABCDEFA" vs "ABAA": length=15(gap=3,min=4,ratio=0.75), alpha=0(same_cnt=2,total=6)
	EXPECT_EQ(sc.get_total_score("ABCDEFA", "ABAA"), 15);
}

TEST_F(similarity_checker_fixture, total_score_100_both_empty) {
	EXPECT_EQ(sc.get_total_score("", ""), 100);
}
TEST_F(similarity_checker_fixture, total_score_100_same_string) {
	EXPECT_EQ(sc.get_total_score("ABC", "ABC"), 100);
}
TEST_F(similarity_checker_fixture, total_score_100_anagram) {
	EXPECT_EQ(sc.get_total_score("ASD", "DSA"), 100);
}

int main() {
	testing::InitGoogleTest();
	return RUN_ALL_TESTS();
}
