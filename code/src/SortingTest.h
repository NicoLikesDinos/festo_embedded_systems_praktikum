 #define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))

struct Section {
    int startIndex;
    int lenght;
    int height;
    int prominence;
};

void medianFilter(std::vector<int>& data, int kernelSize) {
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

int mean(const std::vector<int>& data, int start, int end) {
	if (start < 0 || end >= (int)data.size()) {
        printf("error mean start or end out of range\n");
        exit(EXIT_FAILURE);
	}

	int output = 0;
	int count = end - start;

	if (count < 1) {
        printf("error mean range must be at least 1. start: %d, end: %d\n", start, end);
        exit(EXIT_FAILURE);
	}

    for (int i = start; i < end; ++i) {
        output += data[i];
    }

	return output / count;
}

void fill(std::vector<int>& data, int value, int start, int end) {
	if (start < 0 || end >= (int)data.size()) {
		printf("error fill start or end out of range\n");
		exit(EXIT_FAILURE);
	}

	for (int i = start; i < end; ++i) {
		data[i] = value;
	}
}

std::vector<Section> findSections(std::vector<int>& data, int sectionHeightThreashold, int minSectionLenght) {
	std::vector<Section> sections;

	int startIndex = 0;
	int i = 0;
	for (; i < (int)data.size(); i++) {
		// check if a new section is starting by checking if the threshold is reached
		if (fabs(data[i] - data[startIndex]) > 75) {
			int sectionLength = i - startIndex;
			sections.push_back({startIndex, sectionLength, mean(data, startIndex, i)});
			startIndex = i;
		}
		printf("%f\n", fabs(data[i] - data[startIndex]));
	}

	int sectionLength = i - startIndex;
	printf("data.size() %d\n", data.size());
	sections.push_back({startIndex, sectionLength, mean(data, startIndex, i - 1)});

	return sections;
}

void itemProfileTest() {
	std::ifstream file("Height_Log.csv");

	std::string cell;
	std::vector<int> values;

	if (!file.is_open()) {
		printf("couldn't open file\n");
		return;
	}

	while (std::getline(file, cell, ';')) {
		values.push_back(std::stoi(cell));
	}

	// todo: check the size of the data list

	medianFilter(values, 61);
	std::vector<Section> sections = findSections(values, 75, 20);

	printf("sections count %d\n", sections.size());

	for (auto& section : sections) {
		if (section.lenght < 20) {
			continue;
		}

		// TODO

		printf("start: %d, length: %d, height %d, prominence: %d\n", section.startIndex, section.lenght, section.height, section.prominence);
	}

	std::ofstream fileOut("Height_Log_Filtered.csv");

	if (!fileOut.is_open()) {
		printf("couldn't open output file\n");
		return;
	}

	for (auto value : values) {
		fileOut << value << ";";
	}
}
