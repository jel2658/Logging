#include <string>
#include <fstream>

class File
{
public:
    File(std::string name);
    virtual ~File();

    void Write(std::string data);
    int GetSize();

private:
    std::string m_name;
    std::fstream m_stream;
    int m_fileSize = 0;
};
