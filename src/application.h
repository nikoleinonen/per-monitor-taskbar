#pragma once

#include <windows.h>

class Application {
public:
  static constexpr UINT kShowSettingsMsg = WM_APP + 1;

  Application();
  ~Application();

  Application(const Application &) = delete;
  Application &operator=(const Application &) = delete;

  bool Init(HINSTANCE hInstance);
  int Run();

  void ShowSettings();

  HINSTANCE GetInstance() const { return hInstance_; }

  bool GetStartWithWindows() const;
  void SetStartWithWindows(bool enable);

  static Application *Get() { return instance_; }

private:
  static LRESULT CALLBACK HostWndProc(HWND hwnd, UINT msg, WPARAM wParam,
                                      LPARAM lParam);

  void AddTrayIcon();
  void RefreshTrayIcon();
  void RemoveTrayIcon();
  void ShowTrayMenu();

  static Application *instance_;

  HINSTANCE hInstance_ = nullptr;
  HWND hostWindow_ = nullptr;
  HWND settingsWindow_ = nullptr;
  HICON trayIcon_ = nullptr;
  WORD trayIconId_ = 0;
  int trayIconPx_ = 0;
  UINT taskbarCreatedMsg_ = 0;
};
