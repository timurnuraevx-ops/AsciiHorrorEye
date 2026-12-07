#include <random>
#include <chrono>
#include <csignal>
#include <signal.h>
#include <thread>
#include <iostream>
#include "EyeGenerator.hpp"
#include "EyeSpecs.hpp"
#include "TerminalRenderer.hpp"
#include "Colorizer.hpp"
#include "EyeAnimation.hpp"
#include "MouseController.hpp"

class TerminalGuard {
private:
  MouseController& mouse_;

public:
  explicit TerminalGuard(MouseController& mouse) : mouse_(mouse) {
  }
  ~TerminalGuard() {
    mouse_.DisableMouseTracking();

    std::cout << "\033[0m";
    std::cout << "\033[?25h";
    std::cout.flush();
  }
};

volatile std::sig_atomic_t running = 1;

void HandleSignal(int sig) {
    running = 0;
}

EyeAnimation::EyeAnimation(const EyeSpec& spec) : spec_(spec), terminal(spec), fps(spec.fps), is_blinking(false), 
                            blink_shots(spec.blink_shots), blink_closing(false), shots_before_blink(spec.shots_before_blink),
                            blink_cnt(0), tremble_shots(spec.tremble_shots), shots_before_tremble(spec.shots_before_tremble),
                            tremble_cnt(0), is_trembling(false), mouse(spec), x_dir(0.0), y_dir(0.0), gen(std::random_device{}()) {
}

void EyeAnimation::UpdateMovement() {
  if (is_blinking) {
    if (blink_cnt < blink_shots && !blink_closing) {
      blink_cnt++;
    } else if (blink_cnt == blink_shots) {
      blink_closing = true;
      blink_cnt--;
    } else if (blink_cnt > 0) {
      blink_cnt--;
    } else {
      is_blinking = false;
      std::uniform_real_distribution dist(0.5,2.0);
      shots_before_blink = static_cast<int>(static_cast<double>(spec_.shots_before_blink) * dist(gen));
      terminal.SetEyeState(1.0, x_dir, y_dir);
      blink_closing = false;
    }
  } else {
    if (shots_before_blink == 0) {
      is_blinking = true;
      blink_cnt = 0;
    } else {
      shots_before_blink--;
    }
  }

  if (is_trembling) {
    if (tremble_cnt == tremble_shots) {
      std::uniform_real_distribution dist(0.5,2.0);
      terminal.SetPupilRadius(spec_.pupil_radius);
      is_trembling = false;
      shots_before_tremble = static_cast<int>(static_cast<double>(spec_.shots_before_tremble) * dist(gen));
      tremble_cnt = 0;
    }  else if (tremble_cnt == 0) {
      std::uniform_int_distribution dist(-2, 2);
      terminal.SetPupilRadius(spec_.pupil_radius + dist(gen));
      tremble_cnt++;
    } else {
      tremble_cnt++;
    }
  } else {
    if (shots_before_tremble == 0) {
      is_trembling = true;
      tremble_cnt = 0;
    } else {
      shots_before_tremble--;
    }
  }

  mouse.ReadMouse();
  double target_x_dir = mouse.x_dir;
  double target_y_dir = mouse.y_dir;

  x_dir = x_dir + 0.3 * (target_x_dir - x_dir);
  y_dir = y_dir + 0.3 * (target_y_dir - y_dir);
  if (is_blinking) {
    double openess = 1 - static_cast<double>(blink_cnt) / static_cast<double>(blink_shots);
    terminal.SetEyeState(openess, x_dir, y_dir);
  } else {
    terminal.SetEyeState(1.0, x_dir, y_dir);
  }
}

void EyeAnimation::StartAnimation() {
  mouse.EnableMouseTracking();
  const auto frame_duration = std::chrono::milliseconds(1000 / fps);
  terminal.ClearScreen();
  struct sigaction sa {};
  sa.sa_handler = HandleSignal;
  sigemptyset(&sa.sa_mask);
  sa.sa_flags = 0;
  TerminalGuard guard(mouse);
  sigaction(SIGINT, &sa, nullptr);
  sigaction(SIGTERM, &sa, nullptr);
  while (running) {
    UpdateMovement();
    terminal.Render();
    std::this_thread::sleep_for(frame_duration);
  }

  std::cout << "\033[0m";
  std::cout << "\033[?25h";
  std::cout.flush();
  mouse.DisableMouseTracking();
}