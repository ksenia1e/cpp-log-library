#include <iostream>
#include "LogLibrary.h"
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <atomic>
#include <string>
#include <chrono>
#include <iomanip>
#include <cstring>

struct message {
   char text[1024];
   Logger::Priority message_priority;
   char time[20];
};

std::queue<message> message_queue;
std::mutex mtx;
std::condition_variable cv;
std::atomic<bool> is_prog_running{ true };

Logger::Priority parsePriority(const std::string& str) {
   if (str == "Low") return Logger::Low;
   if (str == "Medium") return Logger::Medium;
   if (str == "High") return Logger::High;
   return Logger::High;
}

void thread_worker(Logger& log) {
   while (true) {

      std::unique_lock<std::mutex> lock(mtx);

      cv.wait(lock, [] {
         return !message_queue.empty() || !is_prog_running;
         });

      if (!is_prog_running && message_queue.empty())
         break;

      message mes = message_queue.front();
      message_queue.pop();

      lock.unlock();
      log.create_log(mes.text, mes.message_priority, mes.time);
   }
}

int main(int argc, char* argv[]) {

   if (argc < 3) {
      std::cerr << "Использование: " << argv[0]
         << " <file_name> <priority>" << std::endl;
      std::cerr << "Приоритет: 0 - Low, 1 - Medium, 2 - High" << std::endl;
      return 1;
   }

   const char* filename = argv[1];
   int priority_num = -1;
   try {
      priority_num = std::stoi(argv[2]);
   }
   catch (const std::invalid_argument& e) {
      std::cerr << "Ошибка ввода. Приоритет: 0 - Low, 1 - Medium, 2 - High" << std::endl;
      return 1;
   }

   Logger::Priority default_priority;

   switch (priority_num) {
   case 0: 
      default_priority = Logger::Low; 
      break;
   case 1: 
      default_priority = Logger::Medium; 
      break;
   case 2: 
      default_priority = Logger::High; 
      break;
   default:
      std::cerr << "Неверный приоритет. Используйте 0, 1 или 2" << std::endl;
      return 1;
   }

   Logger log{ filename, default_priority };

   std::thread writer(thread_worker, std::ref(log));

   while (true) {
      std::cout << "\n=== Меню ===\n";
      std::cout << "0 - Ввести сообщение" << std::endl;
      std::cout << "1 - Изменить уровень важности по умолчанию" << std::endl;
      std::cout << "2 - Выход" << std::endl;
      std::cout << "Выберите действие: ";

      std::string mode_line;
      std::getline(std::cin, mode_line);

      if (mode_line.empty()) continue;
      int mode = -1;
      try {
         mode = std::stoi(mode_line);
      }
      catch (const std::invalid_argument& e) {
         std::cerr << "Ошибка ввода. Введено не число" << std::endl;
         continue;
      }

      switch (mode) {
      case 0:
      {
         std::cout << "Введите сообщение: ";
         std::string text_line;
         std::getline(std::cin, text_line);
         if (text_line.empty())
            continue;

         message mes;
         std::strncpy(mes.text, text_line.c_str(), sizeof(mes.text) - 1);
         mes.text[sizeof(mes.text) - 1] = '\0';

         std::cout << "Введите уровень важности (Low/Medium/High, Enter = default): ";
         std::string level_str;
         std::getline(std::cin, level_str);

         mes.message_priority = level_str.empty()
            ?  default_priority
            : parsePriority(level_str);

         auto timestamp = std::chrono::system_clock::now();
         std::time_t now_time = std::chrono::system_clock::to_time_t(timestamp);
         std::tm local_time;
         localtime_r(&now_time, &local_time);
         std::strftime(mes.time, sizeof(mes.time), "%Y-%m-%d %H:%M:%S", &local_time);

         {
            std::lock_guard<std::mutex> lock(mtx);
            message_queue.push(mes);
         }
         cv.notify_one();
         std::cout << "Сообщение добавлено.\n";
         break;
      }

      case 1:
      {
         std::cout << "Введите новый уровень по умолчанию (Low/Medium/High): ";
         std::string default_pr;
         std::getline(std::cin, default_pr);

         Logger::Priority new_default = parsePriority(default_pr);
         log.set_default_priority(new_default);
         default_priority = new_default;

         std::cout << "Уровень важности по умолчанию изменен на " << default_pr << std::endl;
         break;
      }
      case 2:
      {
         is_prog_running = false;
         cv.notify_one();
         writer.join();
         return 0;
      }
      default:
      {
         std::cout << "Неверный ввод. Используйте 0, 1 или 2";
         break;
      }
      }
   }
}