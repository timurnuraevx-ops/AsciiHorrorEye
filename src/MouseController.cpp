#include <termios.h>
#include <unistd.h>
#include <unistd.h>
#include <iostream>
#include <poll.h>
#include "MouseController.hpp"
#include "EyeSpecs.hpp"

MouseController::MouseController(const EyeSpec& spec) : spec_(spec), width(spec.width),
                                height(spec.height), x_dir(0.0), y_dir(0.0){
}

void MouseController::EnableMouseTracking() {
  tcgetattr(STDIN_FILENO, &old_settings_);

  struct termios new_settings = old_settings_;

  new_settings.c_lflag &= ~(ICANON | ECHO);


  new_settings.c_cc[VMIN] = 0;
  new_settings.c_cc[VTIME] = 0;

  tcsetattr(STDIN_FILENO, TCSANOW, &new_settings);
  std::cout << "\033[?1003h";
  std::cout << "\033[?1006h";
  std::cout.flush();
}

void MouseController::DisableMouseTracking() {
  std::cout << "\033[?1003l";
  std::cout << "\033[?1006l";
  std::cout.flush();
  tcsetattr(STDIN_FILENO, TCSANOW, &old_settings_);
}

bool MouseController::ReadMouse() {
  int x = 0;
  int y = 0;
  struct pollfd pfd{};

  pfd.fd = STDIN_FILENO;
  pfd.events = POLLIN;

  int result = poll(&pfd, 1, 0);

  if (result <= 0 || !(pfd.revents & POLLIN)) {
    return false;
  }

  char chunk[256];

  ssize_t bytes_read = read(STDIN_FILENO, chunk, sizeof(chunk));

  if (bytes_read > 0) {
    buffer_.append(chunk, static_cast<size_t>(bytes_read));
  }

  bool received = false;

  while (true) {
    size_t start = buffer_.find("\033[<");
    if (start == std::string::npos) {
      if (buffer_.size() > 2) {
        buffer_.erase(0, buffer_.size() - 2);
      }
      break;
    }

    if (start > 0) {
      buffer_.erase(0, start);
    }

    size_t end = buffer_.find_first_of("Mm", 3);

    if (end == std::string::npos) {
      break;
    }
    int button;
    int mouse_x;
    int mouse_y;

    std::string data = buffer_.substr(3, end - 3);
    if (std::sscanf(
        data.c_str(),
        "%d;%d;%d",
         &button, &mouse_x, &mouse_y
        ) == 3) {

      x = mouse_x;
      y = mouse_y;
      received = true;
    }
    x_dir = static_cast<double>(x - width / 2) / static_cast<double>(width / 2);
    y_dir = static_cast<double>(y - height / 2) / static_cast<double>(height / 2);
    buffer_.erase(0, end + 1);
  }

  return received;
}