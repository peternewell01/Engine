#include "Engine/Core/FileUtils.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"

int FileReadToBuffer(std::vector<uint8_t>& outBuffer, const std::string& fileName)
{
	FILE* file = nullptr;

	int result;
	result = fopen_s(&file, fileName.c_str(), "r");
	if (result != 0)
	{
		ERROR_AND_DIE("Could not open file");
	}
	result = fseek(file, 0, SEEK_END);
	if (result != 0)
	{
		ERROR_AND_DIE("Failed fseek");
	}
	int fileSize = static_cast<int>(ftell(file));
	result = fseek(file, 0, SEEK_SET);
	outBuffer.resize(fileSize);
	fread(outBuffer.data(), 1, fileSize, file);
	fclose(file);
	return fileSize;
}

int FileReadToString(std::string& outString, const std::string& fileName)
{
	std::vector<uint8_t> outputBuffer;
	int size = FileReadToBuffer(outputBuffer, fileName);
	outputBuffer.push_back('\0');
	outString.resize(size);
	for (int i = 0; i < size; i++)
	{
		outString[i] = outputBuffer[i];
	}
	return 0;
}
