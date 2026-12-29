#pragma once
#include "InputSource.h"
#include <vector>
#include <memory>
#include <utility>
#include <string>

enum SourceType
{
    Unbuffered,
    Buffered,
    CppStream
};

class FileDriver
{
private:
    std::vector<std::unique_ptr<InputSource>> sources;

public:
    bool open(const std::string& filename, SourceType type, FileMode mode = Text);
    void close();

    void attach(std::unique_ptr<InputSource> source);
    void detach();

    int read(void* buf, const std::size_t size);
    int read(int& value);
    int read(float& value);
    int read(double& value);
    int readChar(char& symbol);
    bool eof() const;
    void reset();
};
