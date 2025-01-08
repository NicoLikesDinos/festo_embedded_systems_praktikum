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
		3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3139,2689,2311,2287,2336,2586,2664,2688,2654,2296,2272,2311,2301,2303,2499,2593,2636,2652,2680,2691,2243,2275,2302,2289,2272,2288,2305,2351,2360,2496,2464,2461,2460,2439,2428,2371,2495,2488,2428,2447,2400,2488,2494,2431,2383,2497,2488,2462,2430,2300,2311,2295,2287,2300,2288,2305,2680,2680,2607,2621,2566,2207,2243,2311,2311,2300,2261,2266,2288,2575,2558,2590,2647,2463,2300,2319,2280,2243,2247,2275,2304,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640,3640
	};
	evalItemType(values);
	*/
//
//	printf("done\n");
//	return 0;

	//::testing::InitGoogleTest(&argc, argv);
	//int result = RUN_ALL_TESTS();

	handleMainArguments(argc, argv);
	{
		LOG("[Main] Hello World from FESTO_" << g_festoNumber << "!");

		FestoCore festoCore;
		festoCore.run();


	}
	LOG("[Main] end");
}
