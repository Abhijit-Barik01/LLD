#include<ctime>
#include<iostream>
#include<mutex>
#include<string>
enum class LogLevel
{
    INFO,
    WARNING,
    ERROR
};

class Logger
{
    public:

       static Logger&  getInstance()
       {
         static Logger logger;
         return logger;
       }

      //block copy constructor

       Logger(const Logger&) = delete;

       //block copy assignment operator
       Logger& operator=(const Logger&) = delete;



       void log(LogLevel level, const std::string& msg)
       {

        std::lock_guard<std::mutex>lock(mutex_);

        std::cout << "[" << std::time(nullptr) << "]"
                  <<"[" <<levelToString(level) <<"]"
                  << msg <<"\n";

       }

       void info(const std::string& msg)
       {
        log(LogLevel::INFO,msg);

       }

        void warning(const std::string& msg)
       {
        log(LogLevel::WARNING,msg);
        
       }

        void error(const std::string& msg)
       {
        log(LogLevel::ERROR,msg);
        
       }

    private:
        Logger() = default;
        ~Logger() = default;

        std::mutex mutex_;


        static std::string levelToString(LogLevel level)
        {
            if(level == LogLevel::INFO)
            {
                return "INFO";

            }

            if(level == LogLevel::WARNING)
            {
                return "WARNING";

            }

          
                return "ERROR";

        }

    
};


int main()
{
    Logger& logger = Logger::getInstance();

    logger.info("Application Started\n");
    logger.warning("memory usage is high\n");
    logger.error("Database connection is failed ");

    return 0;

}