#pragma once
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Math/AABB2.hpp"
#include "Engine/Core/EventSystem.hpp"
#include <string>
#include <vector>


class BitmapFont;
class Timer;

enum class DevConsoleMode
{
	HIDDEN,
	OPEN_FULL,
	NUM_MODES
};

struct DevConsoleLine
{
public:
	DevConsoleLine(std::string const& text, int frameNumber, float timeStamp, Rgba8 color);

	std::string m_text;
	int m_frameNumber;
	float m_timeStamp;
	Rgba8 m_color;
};

struct DevConsoleConfig
{
	std::string m_fontName = "null";
	AABB2 m_bounds;
	bool m_isEnabled = true;
	float m_topOfDevConsole = 200.f;
};

class DevConsole
{
public:
	DevConsole(DevConsoleConfig const& config);
	~DevConsole();

	void Startup();
	void Shutdown();
	void BeginFrame();
	void EndFrame();

	void Render(AABB2 const& bounds) const;
	bool Execute(std::string const& consoleCommandText);
	void AddLine(Rgba8 const& color, std::string const& text);

	DevConsoleMode GetMode() const;
	void SetMode(DevConsoleMode mode);
	void ToggleMode();
	bool IsOpen() const;
	void HandleKeyPressed(unsigned char keyCode);
	void HandleCharPressed(unsigned char keyCode);



	static const Rgba8 DEV_ERROR;
	static const Rgba8 WARNING;
	static const Rgba8 INFO_MAJOR;
	static const Rgba8 INFO_MINOR;
	static const Rgba8 INPUT_TEXT;
	static const Rgba8 INPUT_INSERTION_POINT;

	static bool Event_KeyPressed(EventArgs& args);
	static bool Event_CharInput(EventArgs& args);

	static bool Command_Clear(EventArgs& args);
	static bool Command_Help(EventArgs& args);

protected:
	void RenderOpenFull(AABB2 const& bounds, std::string& fontName, float fontAspect = 1.f) const;

protected:
	DevConsoleConfig m_config;
	DevConsoleMode m_mode = DevConsoleMode::HIDDEN;
	bool m_isOpen = false;
	std::string m_inputText;
	int m_insertionPoint = 0;
	
	Timer* m_insertionPointBlinkTimer = nullptr;
	bool m_insertionPointVisible = true;
	std::vector<std::string> m_commandHistory;
	int m_commandSearchIndex = -1;
	std::vector<DevConsoleLine> m_lines;
	int m_frameNumber = 0;
	

};