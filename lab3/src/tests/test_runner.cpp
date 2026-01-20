#include "testing.h"

int run(int argc, char** argv) {
    testing::InitGoogleTest(&argc, argv);

    int test_result = RUN_ALL_TESTS();

    if (test_result == 0) {
        ::benchmark::Initialize(&argc, argv);
        if (::benchmark::ReportUnrecognizedArguments(argc, argv))
            return 1;
        ::benchmark::RunSpecifiedBenchmarks();
    }

    return test_result;
}