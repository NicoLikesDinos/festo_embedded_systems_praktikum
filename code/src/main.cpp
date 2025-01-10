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
		3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,2286,2176,2208,2203,2319,2383,2370,2335,2256,2168,2176,2191,2224,2207,2207,2249,2308,2343,2341,2360,2368,2368,2368,2336,2272,2201,2207,2201,2175,2174,2176,2175,2191,2239,2350,2400,2367,2384,2367,2371,2367,2399,2367,2367,2367,2384,2371,2364,2364,2364,2367,2367,2368,2343,2353,2339,2352,2343,2360,2352,2336,2271,2240,2176,2145,2168,2169,2200,2199,2239,2263,2288,2319,2367,2416,2396,2367,2367,2344,2330,2267,2208,2192,2191,2177,2171,2159,2175,2192,2240,2304,2344,2369,2369,2392,2352,2364,2321,2239,2222,2176,2204,2216,2208,2175,2160,2175,2176,2183,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625,3625
	};
	evalItemType(values, false);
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
