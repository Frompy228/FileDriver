#define _CRT_SECURE_NO_WARNINGS
#include "InputSource.h"
#include <io.h>
#include <fcntl.h>



InputSource::~InputSource()
{

}


CrtDescriptorSource::CrtDescriptorSource(int fd_opened)
{
	fd = fd_opened;
}

bool CrtDescriptorSource::open(const std::string& filename, FileMode mode)
{
	if (fd != -1)
	{
		return false;
	}

	if (mode == Binary)
	{
		fd = _open(filename.c_str(), _O_RDONLY | _O_BINARY);
	}
	else
	{
		fd = _open(filename.c_str(), _O_RDONLY | _O_TEXT);
	}

	if (fd != -1)
	{
		return true;
	}

	return false;
}

int  CrtDescriptorSource::read(char* symbols, int size)
{
	if (fd == -1)
	{
		return -1;
	}

	return _read(fd, symbols, size);
}

void CrtDescriptorSource::close()
{
	if (fd != -1)
	{
		_close(fd);
	}
	fd = -1;
}

void CrtDescriptorSource::reset()
{
	_lseek(fd, 0, SEEK_SET);
}



CFileSource::CFileSource(FILE* file_opened)
{
	file = file_opened;
}

bool CFileSource::open(const std::string& filename, FileMode mode)
{

	if (file != NULL)
	{
		return false;
	}

	if (mode == Binary)
	{
		file = fopen(filename.c_str(), "rb");
	}
	else
	{
		file = fopen(filename.c_str(), "r");
	}

	if (file != NULL)
	{
		return true;
	}

	return false;
}

int  CFileSource::read(char* symbols, int size)
{
	if (file == NULL)
	{
		return -1;
	}

	int prochel = fread(symbols, 1, size, file);

	if (ferror(file))
	{
		return -1;
	}

	return prochel;
}

void CFileSource::close()
{
	if (file != NULL)
	{
		fclose(file);
	}
	file = NULL;
}

void CFileSource::reset()
{
	fseek(file, 0, SEEK_SET);
}



CppStreamSource::CppStreamSource(std::ifstream& file_opened)
{
	OwnFile = std::move(file_opened);
}

bool CppStreamSource::open(const std::string& filename, FileMode mode)
{


	if (OwnFile.is_open())
	{
		return false;
	}

	if (mode == Binary)
	{
		OwnFile.open(filename, std::ios::in | std::ios::binary);
	}
	else
	{
		OwnFile.open(filename, std::ios::in);
	}


	return OwnFile.is_open();
	
}

int  CppStreamSource::read(char* symbols, int size)
{
	if (OwnFile.is_open() == 0)
	{
		return -1;
	}

	OwnFile.read(symbols, size);

	int prochel = OwnFile.gcount();

	if (OwnFile.bad())
	{
		return -1;
	}

	return prochel;
}

void CppStreamSource::close()
{
	if (OwnFile.is_open())
	{
		OwnFile.close();
	}
}

void CppStreamSource::reset()
{
	OwnFile.clear();
	OwnFile.seekg(0, std::ios::beg);
}
