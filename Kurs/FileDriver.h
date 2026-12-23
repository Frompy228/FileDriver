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

struct SourceFrame
{
    std::unique_ptr<InputSource> source;
    bool owner;
    FileMode mode;

    SourceFrame(std::unique_ptr<InputSource> source, bool owner, FileMode mode)
    {
        this->owner = owner;
        this->source = std::move(source);
        this->mode = mode;
    }

    SourceFrame(SourceFrame&& other)
    {
        owner = other.owner;
        source = std::move(other.source);
        mode = other.mode;
    }

    ~SourceFrame()
    {
        if (!owner)
            source.release();
    }
};

class FileDriver
{
private:
    std::vector<std::unique_ptr<SourceFrame>> sources;

public:
    ~FileDriver();

    bool open(const std::string& filename, SourceType type, FileMode mode = Text);
    void close();

    void attach(std::unique_ptr<InputSource> source, FileMode mode = Text);
    void detach();

    int read(char* symbols, int size);
    int read(int& value);
    int read(float& value);
    int read(double& value);
    int readChar(char* symbol);
    bool eof() const;
    void reset();
};