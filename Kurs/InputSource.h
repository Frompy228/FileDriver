#pragma once
#include <cstdio>
#include <fstream>
#include <string>
#include <cstddef>

enum FileMode
{
    Text,
    Binary
};

class InputSource
{
protected:
    FileMode fileMode = Text;

public:
    InputSource() = default;
    InputSource(const InputSource&) = delete;
    InputSource& operator=(const InputSource&) = delete;
    virtual ~InputSource() = default;

    FileMode getMode() const
    {
        return fileMode;
    }

    virtual bool open(const std::string& filename, FileMode mode = Text) = 0;
    virtual int read(void* buf, const std::size_t size) = 0;
    virtual void close() = 0;
    virtual void reset() = 0;

};

class CrtDescriptorSource : public InputSource
{
private:
    int fd = -1;

public:
    CrtDescriptorSource() = default;
    CrtDescriptorSource(int fd_opened, FileMode mode = Text);
    ~CrtDescriptorSource() override;
    virtual bool open(const std::string& filename, FileMode mode = Text) override;
    virtual int read(void* buf, const std::size_t size) override;
    virtual void close() override;
    virtual void reset() override;
};

class CFileSource : public InputSource
{
private:
    FILE* file = nullptr;

public:
    CFileSource() = default;
    CFileSource(FILE* file_opened, FileMode mode = Text);
    ~CFileSource() override;
    virtual bool open(const std::string& filename, FileMode mode = Text) override;
    virtual int read(void* buf, const std::size_t size) override;
    virtual void close() override;
    virtual void reset() override;
};

class CppStreamSource : public InputSource
{
private:
    std::ifstream OwnFile;

public:
    CppStreamSource() = default;
    CppStreamSource(std::ifstream& file_opened, FileMode mode = Text);
    ~CppStreamSource() override;
    virtual bool open(const std::string& filename, FileMode mode = Text) override;
    virtual int read(void* buf, const std::size_t size) override;
    virtual void close() override;
    virtual void reset() override;
};
