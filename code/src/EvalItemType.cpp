/*
 * EvalType.cpp
 *
 *  Created on: 08.01.2025
 *      Author: Nico
 */

#include "EvalItemType.h"

#include <math.h>
#include <iostream>
#include <vector>
#include <map>
#include <array>

#include "Events.h"
#include "util.h"
#include "global.h"

#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))

#define H_UNKNOWN -1
#define H_BAND 3640
#define H_HIGH 2268
#define H_MED 2600
#define H_LOW 3000 // todo get correct height
#define H_BIN1 H_MED
#define H_BIN0 (H_HIGH + (H_BIN1 - H_HIGH) / 2)

int idealizedHeights[] = {
	H_UNKNOWN, H_BAND, H_HIGH, H_MED, H_LOW, H_BIN1, H_BIN0
};

struct Profile {
	int pattern[13];
	bool isValid = true;

    Profile(std::initializer_list<int> init) {
        std::copy(init.begin(), init.end(), pattern);
        isValid = true;
    }
};

struct Section {
    int startIndex;
    int length;
    int height;
};

static std::map<ItemPayload::ItemType, Profile> heightProfiles = {
    {
        ItemPayload::ITEM_TYPE_BINARY_0,
        Profile{ { H_BAND, H_HIGH, H_BIN0, H_HIGH, H_BIN0, H_HIGH, H_BIN0, H_HIGH, H_BIN0, H_HIGH, H_BIN0, H_HIGH, H_BAND } }
    },
    {
        ItemPayload::ITEM_TYPE_BINARY_1,
        Profile{ { H_BAND, H_HIGH, H_BIN0, H_HIGH, H_BIN0, H_HIGH, H_BIN1, H_HIGH, H_BIN0, H_HIGH, H_BIN0, H_HIGH, H_BAND } }
    },
    {
        ItemPayload::ITEM_TYPE_BINARY_2,
        Profile{ { H_BAND, H_HIGH, H_BIN0, H_HIGH, H_BIN1, H_HIGH, H_BIN0, H_HIGH, H_BIN1, H_HIGH, H_BIN0, H_HIGH, H_BAND } }
    },
    {
        ItemPayload::ITEM_TYPE_BINARY_3,
        Profile{ { H_BAND, H_HIGH, H_BIN0, H_HIGH, H_BIN1, H_HIGH, H_BIN1, H_HIGH, H_BIN1, H_HIGH, H_BIN0, H_HIGH, H_BAND } }
    },
    {
        ItemPayload::ITEM_TYPE_BINARY_4,
        Profile{ { H_BAND, H_HIGH, H_BIN1, H_HIGH, H_BIN0, H_HIGH, H_BIN0, H_HIGH, H_BIN0, H_HIGH, H_BIN1, H_HIGH, H_BAND } }
    },
    {
        ItemPayload::ITEM_TYPE_BINARY_5,
        Profile{ { H_BAND, H_HIGH, H_BIN1, H_HIGH, H_BIN0, H_HIGH, H_BIN1, H_HIGH, H_BIN0, H_HIGH, H_BIN1, H_HIGH, H_BAND } }
    },
    {
        ItemPayload::ITEM_TYPE_BINARY_6,
        Profile{ { H_BAND, H_HIGH, H_BIN1, H_HIGH, H_BIN1, H_HIGH, H_BIN0, H_HIGH, H_BIN1, H_HIGH, H_BIN1, H_HIGH, H_BAND } }
    },
    {
        ItemPayload::ITEM_TYPE_BINARY_7,
        Profile{ { H_BAND, H_HIGH, H_BIN1, H_HIGH, H_BIN1, H_HIGH, H_BIN1, H_HIGH, H_BIN1, H_HIGH, H_BIN1, H_HIGH, H_BAND } }
    }
};

static void medianFilter(std::vector<int>& data, int kernelSize) {
    if (kernelSize % 2 == 0 || kernelSize <= 0) {
        printf("error kernel must be odd and positive\n");
        exit(EXIT_FAILURE);
    }

    int halfWindow = kernelSize / 2;
    std::vector<int> filteredData(data.size());

    for (size_t i = 0; i < data.size(); ++i) {
        std::vector<int> window;
        window.reserve(kernelSize);

        for (int j = -halfWindow; j <= halfWindow; ++j) {
            int idx = max(0, min(data.size() - 1, i + j));
            window.push_back(data[idx]);
        }

        std::sort(window.begin(), window.end());

        filteredData[i] = window[window.size() / 2];
    }

    data = filteredData;
}

static int mean(const std::vector<int>& data, int start, int end) {
	if (start < 0 || end >= (int)data.size()) {
        printf("error mean start or end out of range\n");
        exit(EXIT_FAILURE);
	}

	int output = 0;
	int count = end - start;

	if (count < 1) {
        LOG("error mean range must be at least 1. start: " << start << ", end: " << end);
        exit(EXIT_FAILURE);
	}

    for (int i = start; i < end; ++i) {
        output += data[i];
    }

	return output / count;
}

static void fill(std::vector<int>& data, int value, int start, int end) {
	if (start < 0 || end >= (int)data.size()) {
		LOG("error fill start or end out of range");
		exit(EXIT_FAILURE);
	}

	for (int i = start; i < end; ++i) {
		data[i] = value;
	}
}

static std::vector<Section> findSections(std::vector<int>& data, int sectionHeightThreashold, int minSectionLenght) {
	std::vector<Section> sections;

//	LOG("data.size()" << data.size())
	int startIndex = 0;
	int i = 0;
	for (; i < (int)data.size(); i++) {
		// check if a new section is starting by checking if the threshold is reached
		if (fabs(data[i] - data[startIndex]) > 75) {
			int sectionLength = i - startIndex;
			if (sectionLength >= minSectionLenght) {
				sections.push_back({startIndex, sectionLength, mean(data, startIndex, i)});
			}
			startIndex = i;
		}
	}

	int sectionLength = i - startIndex;
	if (sectionLength >= minSectionLenght) {
		sections.push_back({startIndex, sectionLength, mean(data, startIndex, i - 1)});
	}

	return sections;
}

static ItemPayload::ItemType getItemType(const std::vector<Section>& sections) {
	// loop sections and see if their height matches the the height of any profile
	// invalidate profiles that don't match
	int validSectionIt = 0;
	for (int i = 0; i < sections.size(); i++) {
		auto& section = sections[i];
		//if (section.length < minSectionLength) {
		//	continue;
		//}

		if (i != 0 && i != sections.size() - 1) {
			if ((sections[i - 1].height < section.height && section.height < sections[i + 1].height) ||
				(sections[i - 1].height > section.height && section.height > sections[i + 1].height)) {
				LOG("found settle\n");
				continue;
			}
		}

		// find the closest known value that is also in tolerance
		int closestDistance = INT_MAX;
		int closestIdealizedHeight = H_UNKNOWN;
		for (auto idealizedHeight : idealizedHeights) {
			int dist = abs(idealizedHeight - section.height);
			if (dist <  closestDistance && dist < 100) {
				closestIdealizedHeight = idealizedHeight;
			}
		}

		int profileIt = 0;
		for(auto& profile : heightProfiles) {
			if (!profile.second.isValid) {
				profileIt++;
				continue;
			}

			profile.second.isValid = closestIdealizedHeight == profile.second.pattern[validSectionIt];

			if (!profile.second.isValid) {
				LOG("number " << profileIt << " not valid anymore. it "<< validSectionIt << ", closestIdealizedHeight " << closestIdealizedHeight << ", expected "<< profile.second.pattern[validSectionIt]);
			}

			profileIt++;
		}

		LOG("section.height " << section.height << ", section.start " << section.startIndex << ", end " << section.startIndex + section.length)

		validSectionIt++;
	}

	// loop the profiles again and count the profiles that are still valid.
	// only one valid profile is expected
	// also reset the isValid variable for the next function call
	ItemPayload::ItemType validItemType = ItemPayload::ITEM_TYPE_UNKNOWN;
	int validProfiles = 0;
	int i = 0;
	for (auto& profile : heightProfiles) {
		if (profile.second.isValid) {
			validItemType = profile.first;
			validProfiles++;
			LOG("[GetItemType] number " << i << " is valid")
		}

		// reset for next use
		profile.second.isValid = true;
		i++;
	}

	// make sure only one profile is still valid. return ITEM_TYPE_UNKNOWN otherwise
	if (validProfiles != 1) {
		LOG("[EvalItemType] valid profile count wasn't 1. it was " << validProfiles);
		return ItemPayload::ITEM_TYPE_UNKNOWN;
	}

	LOG("[EvalItemType] valid profile found " << validItemType)

	return validItemType;
}

#include <string>

ItemPayload::ItemType evalItemType(std::vector<int> values) {
	if (values.size() < 50) {
		LOG("[EvalItemType] there were less than 50 values. this can't be enough for a valid profile\n");
		return ItemPayload::ITEM_TYPE_UNKNOWN;
	}

	// wow thats a shitty fix for the last section having only one belt value
	for (int i = 0; i < 50; i++) {
		values.insert(values.begin(), H_BAND);
		values.push_back(H_BAND);
	}

	std::string valuesstring = "";
	for(int value : values) {
		valuesstring += std::to_string(value) + ";";
	}

	LOG("[EvalItemType] values " << valuesstring)


	medianFilter(values, 3);
	std::vector<Section> sections = findSections(values, 75, 3);

	// at least belt - some height - belt
	if (sections.size() < 3) {
		LOG("[EvalItemType] got less than 3 sections\n");
		return ItemPayload::ITEM_TYPE_UNKNOWN;
	}

	LOG("sections count " << sections.size());

	return getItemType(sections);
}
