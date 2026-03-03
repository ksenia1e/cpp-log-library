#pragma once

//#ifdef _WIN32
//#ifdef LOGLIBRARY_EXPORTS
//#define LOGLIB_MODE __declspec(dllexport)
//#else
//#define LOGLIB_MODE __declspec(dllimport)
//#endif
//#else
#define LOGLIB_MODE
//#endif

#include <string>

class LOGLIB_MODE Logger {
public:
	enum Priority {
		Low,
		Medium,
		High
	};

	Logger(const char* file_name, Priority default_priority);

	void set_default_priority(Priority new_pr);
	void create_log(const char* message, Priority message_priority, const char* time);

private:
	char file_name[256];
	Priority default_priority;

	void output(const char* message, Priority pr, const char* time);
	static const char* priorityToString(Priority pr);
};