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
			8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,2747,2255,2225,2225,2239,2359,2359,2295,2198,2198,2321,2494,2494,2257,2208,2208,2505,2538,2557,2548,2557,2555,2555,2534,2534,2539,2539,2135,2135,2163,2191,2191,2195,2195,2252,2312,2411,2510,2540,2540,2541,2540,2527,2226,2141,2141,2143,2172,2172,2188,2215,2246,2275,2292,2327,2379,2379,2372,2362,2342,2327,2279,2217,2193,2193,2193,2206,2238,2265,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706,8706	};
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
