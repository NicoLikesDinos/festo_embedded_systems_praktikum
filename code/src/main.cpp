#include "FestoCore.h"
#include "gtest/gtest.h"
#include "../tests/test_itemFsm.cpp"

#include "EvalItemType.h"

#define USAGE "Usage %s -festo1 | -festo2\nEdit launch configuration -> Arguments: \"-festo1 | -festo2\"", argv[0]

void handleMainArguments(int argc, char** argv) {
	if (argc < 2) {
		printf(USAGE);
		 exit(EXIT_FAILURE);
	}
	else if (strcmp(argv[1], "-festo1") == 0) {
		g_isFesto1 = true;
		g_isFesto2 = false;
		g_festoNumber = 1;
		system("gns -s -Q");
	}
	else if (strcmp(argv[1], "-festo2") == 0) {
		g_isFesto1 = false;
		g_isFesto2 = true;
		g_festoNumber = 2;
		system("gns -Q");
	}
	else {
		printf(USAGE);
		exit(EXIT_FAILURE);
	}
}

int main(int argc, char** argv) {
	/*
	std::vector<int> values = {
			2736,2204,2270,2161,2335,2496,2479,2280,2215,2208,2247,2199,2302,2321,2337,2352,2335,2343,2336,2247,2232,2206,2183,2192,2206,2199,2206,2247,2499,2515,2492,2495,2504,2544,2544,2544,2527,2494,2497,2519,2566,2552,2531,2552,2531,2511,2527,2527,2535,2531,2556,2528,2479,2479,2471,2264,2215,2207,2179,2192,2191,2191,2182,2179,2232,2311,2352,2352,2368,2368,2339,2352,2344,2272,2240,2243,2248,2236,2191,2192,2208,2191,2239,2471,2497,2528,2552,2531,2519,2511,2424,2207,2208,2179,2195,2191,2192,2191,2208,2215,2179
	};
	evalItemType(values, false);
*/
//
//	printf("done\n");
//	return 0;

	//::testing::InitGoogleTest(&argc, argv);
	//int result = RUN_ALL_TESTS();

	GUI_OUTPUT("Running")

	handleMainArguments(argc, argv);
	{
		LOG("[Main] Hello World from FESTO_" << g_festoNumber << "!");

		FestoCore festoCore;

		festoCore.run();
	}
	LOG("[Main] end");
}
