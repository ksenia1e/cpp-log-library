#include "LogLibrary.h"
#include <fstream>
#include <cstring>
#include <iostream>

Logger::Logger(const char* file_name, Priority default_priority) {
	this->default_priority = default_priority;
	strncpy(this->file_name, file_name, sizeof(this->file_name) - 1);
	this->file_name[sizeof(this->file_name) - 1] = '\0';
}

void Logger::set_default_priority(Priority new_pr) {
	default_priority = new_pr;
}

void Logger::create_log(const char* message, Priority message_priority, const char* time) {
	if (message_priority >= default_priority)
		output(message, message_priority, time);
}

const char* Logger::priorityToString(Priority pr) {
	switch (pr) {
	case Low:
		return "Low";
	case Medium:
		return "Medium";
	case High:
		return "High";
	default:
		return "Unknown";
	}
}

void Logger::output(const char* message, Priority pr, const char* time) {
	std::ofstream out;
	out.open(file_name, std::ios::app);
	if (!out) {
		std::cerr << "Ошибка: не удалось открыть файл журнала: " << file_name << "\n";
		return;
	}

	out << "Message: " << message << std::endl;
	out << "Priority: " << priorityToString(pr) << " Date: " << time << std::endl;
	out << std::endl;
	out.close();
}