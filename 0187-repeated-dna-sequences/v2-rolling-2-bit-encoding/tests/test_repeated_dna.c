#include "repeated_dna.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    CHECK_STRVEC("[AAAAACCCCC,CCCCCAAAAA]", find_repeated_dna_sequences("AAAAACCCCCAAAAACCCCCCAAAAAGGGTTT"));
    CHECK_STRVEC("[AAAAAAAAAA]", find_repeated_dna_sequences("AAAAAAAAAAAAA"));
    CHECK_STRVEC("[]", find_repeated_dna_sequences("ACGT"));
    CHECK_STRVEC("[]", find_repeated_dna_sequences("ACGTACGTAC"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
