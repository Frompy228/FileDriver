#pragma once
#include <cstdio>
#include <fstream>


enum FileMode
{
	Text,
	Binary
};



class InputSource
{
public:
	virtual ~InputSource();
	virtual bool open(const std::string& filename, FileMode mode = Text) = 0;
	virtual int read(char* symbols, int size) = 0;
	virtual void close() = 0;
	virtual void reset() = 0;

};


class CrtDescriptorSource : public InputSource
{
private:
	int fd = -1;

public:
	CrtDescriptorSource() = default;
	CrtDescriptorSource(int fd_opened);
	virtual bool open(const std::string& filename, FileMode mode = Text) override;
	virtual int read(char* symbols, int size) override;
	virtual void close() override;
	virtual void reset() override;
};


class CFileSource : public InputSource
{
private:
	FILE* file = nullptr;

public:
	CFileSource() = default;
	CFileSource(FILE* file_opened);
	virtual bool open(const std::string& filename, FileMode mode = Text) override;
	virtual int read(char* symbols, int size) override;
	virtual void close() override;
	virtual void reset() override;
};


class CppStreamSource : public InputSource
{
private:
	std::ifstream OwnFile;

public:
	CppStreamSource() = default;
	CppStreamSource(std::ifstream& file_opened);
	virtual bool open(const std::string& filename, FileMode mode = Text) override;
	virtual int read(char* symbols, int size) override;
	virtual void close() override;
	virtual void reset() override;
};