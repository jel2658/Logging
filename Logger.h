#include <string>
#include <fstream>
#include <vector>
#include <mutex>

#include "File.h"

class Logger
{
protected:
    // Type definitions
    enum class Level : int {
        Debug = 0,
        Info = 1,
        Warning = 2,
        Error = 3,
        Fatal = 4
    } m_level;

    class LogFormat
    {
        bool timestamp = true;
        bool level = true;
        bool threadID = false;
    public:
        bool Timestamp() { return timestamp; }
        void SetTimestamp(bool timestamp) { this->timestamp = timestamp; }
        
        bool Level() { return level; }
        void SetLevel(bool level) { this->level = level; }

        bool ThreadID() { return threadID; }
        void SetThreadID(bool threadID) { this->threadID = threadID; }
    } m_logFormat;

public:
    // methods
    Logger(std::string fileName);
    virtual ~Logger();

    void Log(const char* message);
    void Log(const std::string message);
    void Log(const std::string fileName, const std::string message);
    void Log(const std::stringstream& message);

    bool OpenFile(std::string fileName);
    void AddFile(std::string fileName);
    void CloseFile(std::string fileName);

    void SetMaxSize(int maxSize);
    void SetLevel(Level level);
    void SetLogFormat(bool timestamp, bool level, bool threadID);

private:
    void InternalLog(std::fstream& stream, const std::string message);

    // variables
    int m_lastError = 0;
    int m_maxSize = -1;
    int m_currentSize = 0; // Size of main message log.
    int m_numFiles = 0;
    int m_numConcurrentFiles = 1;
    std::string m_fileName = ""; // Main file name
    std::fstream m_fileStream; // Main file stream
    std::vector<std::string> m_fileNames; // All file names
    std::vector<std::fstream> m_fileStreams; // All file streams
    std::mutex m_logMutex;
};
