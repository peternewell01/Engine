#include "Engine/Core/DevConsole.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Renderer/BitmapFont.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Core/Time.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Core/Clock.hpp"
#include "Engine/Core/Timer.hpp"
#include "Engine/Input/InputSystem.hpp"
#include "Engine/Math/MathUtils.hpp"


const Rgba8 DevConsole::DEV_ERROR = Rgba8::Red(255);
const Rgba8 DevConsole::WARNING = Rgba8::Yellow(255);
const Rgba8 DevConsole::INFO_MAJOR = Rgba8::Green(255);
const Rgba8 DevConsole::INPUT_TEXT = Rgba8::Cyan(255);
const Rgba8 DevConsole::INPUT_INSERTION_POINT = Rgba8::White(255);
const Rgba8 DevConsole::INFO_MINOR = Rgba8(150, 255, 0, 255);

DevConsole::DevConsole(DevConsoleConfig const& config)
	:m_config(config)
{
	
}

DevConsole::~DevConsole()
{
}

void DevConsole::Startup()
{
	m_insertionPointBlinkTimer = new Timer(.5, &Clock::GetSystemClock());
	SubscribeEventCallbackFunction("KeyPressed", Event_KeyPressed);
	SubscribeEventCallbackFunction("CharPressed", Event_CharInput);
	SubscribeEventCallbackFunction("Help", Command_Help);
	SubscribeEventCallbackFunction("Clear", Command_Clear);
}

void DevConsole::Shutdown()
{
	delete m_insertionPointBlinkTimer;
	m_insertionPointBlinkTimer = nullptr;
}

void DevConsole::BeginFrame()
{
	m_frameNumber++;
	if (!m_insertionPointBlinkTimer->IsStopped())
	{
		if (m_insertionPointBlinkTimer->DecrementPeriodIfElapsed())
		{
			m_insertionPointVisible = !m_insertionPointVisible;
		}
	}

}

void DevConsole::EndFrame()
{
	
}

void DevConsole::Render(AABB2 const& bounds) const
{
	if(m_mode == DevConsoleMode::HIDDEN) { return; }

	if (m_mode == DevConsoleMode::OPEN_FULL)
	{
		std::string font = m_config.m_fontName;
		RenderOpenFull(bounds, font, .5f);
	}
	
}

bool DevConsole::Execute(std::string const& consoleCommandText)
{
	bool executedCommand = false;
	Strings commands = SplitStringOnDelimiter(consoleCommandText, '\n');
	Strings commandSegments;
	for (int i = 0; i < (int)commands.size(); ++i)
	{
		commandSegments = SplitStringOnDelimiter(commands[i], ' ');
		if ((int)commandSegments.size() <= 0)
		{
			return false;
		}
		std::string eventName = commandSegments[0];
		if ((int)commandSegments.size() > 1)
		{
			Strings allParamsAndValues;
			for (int paramIndex = 1; paramIndex < (int)commandSegments.size(); ++paramIndex)
			{
				Strings parameterNameAndValue = SplitStringOnDelimiter(commandSegments[paramIndex], '=');
				for (int j = 0; j < (int)parameterNameAndValue.size(); ++j)
				{
					allParamsAndValues.push_back(parameterNameAndValue[j]);
				}
			}
			if (allParamsAndValues.size() > 1)
			{
				EventArgs args;
				for (int paramIndex = 0; paramIndex < (int)allParamsAndValues.size(); paramIndex += 2)
				{
					args.SetValue(allParamsAndValues[paramIndex], allParamsAndValues[paramIndex + 1]);
				}
				
				FireEvent(eventName, args);
				executedCommand = true;
			}
			else if(allParamsAndValues.size() > 0)
			{
				EventArgs args;
				args.SetValue(allParamsAndValues[0], "");
				FireEvent(eventName, args);
				executedCommand = true;
			}
		}
		else
		{
			FireEvent(eventName);
			executedCommand = true;
		}
		if (executedCommand)
		{
			if (eventName != "Clear")
			{
				AddLine(INFO_MAJOR, "Executed Command " + eventName);
			}
		}
	}
	
	return executedCommand;
}

void DevConsole::AddLine(Rgba8 const& color, std::string const& text)
{
	DevConsoleLine newLine = DevConsoleLine(text, m_frameNumber, static_cast<float>(GetCurrentTimeSeconds()), color);
	m_lines.push_back(newLine);
}

DevConsoleMode DevConsole::GetMode() const
{
	return m_mode;
}

void DevConsole::SetMode(DevConsoleMode mode)
{
	m_mode = mode;
	if (m_mode == DevConsoleMode::HIDDEN)
	{
		m_isOpen = false;
		m_insertionPointBlinkTimer->Stop();
	}
	else
	{
		m_isOpen = true;
		m_insertionPointBlinkTimer->Start();
	}
}

void DevConsole::ToggleMode()
{
	int newModeNum = static_cast<int>(m_mode);
	newModeNum = (newModeNum + 1) % static_cast<int>(DevConsoleMode::NUM_MODES);
	m_mode = static_cast<DevConsoleMode>(newModeNum);
	if (m_mode == DevConsoleMode::HIDDEN)
	{
		m_isOpen = false;
		m_insertionPointBlinkTimer->Stop();
	}
	else
	{
		m_isOpen = true;
		m_insertionPointBlinkTimer->Start();
	}
}

bool DevConsole::IsOpen() const
{
	return m_isOpen;
}

void DevConsole::HandleKeyPressed(unsigned char keyCode)
{
	m_insertionPointVisible = true;
	m_insertionPointBlinkTimer->Start();
	if (keyCode == KEYCODE_BACK && m_insertionPoint > 0)
	{
		m_inputText.erase((size_t)m_insertionPoint - 1, (size_t)1);
		m_insertionPoint--;
	}
	if (keyCode == KEYCODE_ENTER)
	{
		if ((int)m_inputText.size())
		{
			AddLine(INPUT_TEXT, m_inputText);
			Execute(m_inputText);
			m_commandHistory.push_back(m_inputText);
			m_commandSearchIndex = (int) m_commandHistory.size();
			m_inputText = "";
			m_insertionPoint = 0;
		}
		else
		{
			SetMode(DevConsoleMode::HIDDEN);
		}
	}
	if (keyCode == KEYCODE_ACCENT)
	{
		ToggleMode();
	}
	if (keyCode == KEYCODE_ESC)
	{
		if ((int)m_inputText.size() == 0)
		{
			SetMode(DevConsoleMode::HIDDEN);
		}
		else
		{
			m_inputText = "";
			m_insertionPoint = 0;
		}
	}
	if (keyCode == KEYCODE_LEFTARROW && m_insertionPoint > 0)
	{
		m_insertionPoint--;
	}
	if (keyCode == KEYCODE_RIGHTARROW && m_insertionPoint < (int)m_inputText.size())
	{
		m_insertionPoint++;
	}
	if (keyCode == KEYCODE_HOME)
	{
		m_insertionPoint = 0;
	}
	if (keyCode == KEYCODE_END)
	{
		m_insertionPoint = (int) m_inputText.size();
	}
	if (keyCode == KEYCODE_DELETE && m_insertionPoint < (int) m_inputText.size())
	{
		m_inputText.erase((size_t)m_insertionPoint, (size_t)1);
	}

	if (keyCode == KEYCODE_UPARROW && m_commandSearchIndex > -1)
	{
		m_commandSearchIndex--;
		if (m_commandSearchIndex == -1)
		{
			m_inputText = "";
			m_insertionPoint = 0;
			//m_commandSearchIndex++;
		}
		else
		{
			m_inputText = m_commandHistory[m_commandSearchIndex];
			m_insertionPoint = (int)m_inputText.size();
		}
		
	}

	if (keyCode == KEYCODE_DOWNARROW && m_commandSearchIndex < (int)m_commandHistory.size())
	{
		m_commandSearchIndex++;
		if (m_commandSearchIndex == (int)m_commandHistory.size())
		{
			m_inputText = "";
			m_insertionPoint = 0;
			//m_commandSearchIndex--;
		}
		else
		{
			m_inputText = m_commandHistory[m_commandSearchIndex];
			m_insertionPoint = (int) m_inputText.size();
		}
	
	}
	
}
void DevConsole::HandleCharPressed(unsigned char keyCode)
{
	if (keyCode >= 32 && keyCode <= 126)
	{
		m_inputText.insert((size_t)m_insertionPoint, (size_t)1, keyCode);
		m_insertionPoint++;
		m_insertionPointBlinkTimer->Start();
		m_insertionPointVisible = true;
	}
}

bool DevConsole::Event_KeyPressed(EventArgs& args)
{
	
	if (g_engine->m_devConsole->IsOpen())
	{
		unsigned char keyCode = static_cast<unsigned char>(args.GetValue("KeyCode", -1));
		g_engine->m_devConsole->HandleKeyPressed(keyCode);
		return true;
	}
	else
	{
		return false;
	}
	
}

bool DevConsole::Event_CharInput(EventArgs& args)
{
	if (g_engine->m_devConsole->IsOpen())
	{
		unsigned char keyCode = static_cast<unsigned char>(args.GetValue("KeyCode", -1));
		g_engine->m_devConsole->HandleCharPressed(keyCode);
		return true;
	}
	else
	{
		return false;
	}
}

bool DevConsole::Command_Clear(EventArgs& args)
{
	(void)(args);
	g_engine->m_devConsole->m_lines.clear();
	return false;
}

bool DevConsole::Command_Help(EventArgs& args)
{
	(void)(args);
	std::vector<std::string> eventNames;
	g_engine->m_eventSystem->GetAllEvents(eventNames);
	g_engine->m_devConsole->AddLine(INFO_MAJOR, "List of Commands");

	for (int eventIndex = 0; eventIndex < (int)eventNames.size(); ++eventIndex)
	{
		g_engine->m_devConsole->AddLine(INFO_MAJOR, eventNames[eventIndex]);
	}

	return true;
}


void DevConsole::RenderOpenFull(AABB2 const& bounds, std::string& fontName, float fontAspect) const
{
	std::vector<Vertex> consoleVerts;
	std::vector<Vertex> bgQuadVerts;
	BitmapFont* textFont = g_engine->m_renderer->CreateOrGetFontFromFile(fontName.c_str());
	
	AddVertsForAABB2(bgQuadVerts, bounds.m_mins, bounds.m_maxs, Rgba8::Black(127), AABB2(0.f, 0.f, 1.f, 1.f));

	int inverseIndex = (int) m_lines.size();
	int numOverflowLines = 0;
	if ((int)m_lines.size() * 20.f >= (m_config.m_topOfDevConsole - 20.f))
	{
		float amountOfOverflow = ((float)m_lines.size() * 20.f) - (m_config.m_topOfDevConsole - 20.f);
		amountOfOverflow /= 20.f;
		if (amountOfOverflow > 0.f)
		{
			numOverflowLines = static_cast<int>(amountOfOverflow);
		}

	}
	for (int line = 0; line < (int)m_lines.size(); ++line)
	{
		if (line >= numOverflowLines)
		{
			textFont->AddVertsForTextInBox2D(consoleVerts, m_lines[line].m_text, bounds, 20.f, m_lines[line].m_color, fontAspect, Vec2(0.f, .01f + (.025f * inverseIndex)), TextBoxMode::SHRINK_TO_FIT);
			
		}
		inverseIndex--;
	}

	std::vector<Vertex> inputTextVerts;
	
	textFont->AddVertsForTextInBox2D(inputTextVerts, m_inputText, bounds, 20.f, INPUT_TEXT, fontAspect, Vec2(0.f, 0.f), TextBoxMode::SHRINK_TO_FIT);

	
	

	g_engine->m_renderer->SetBlendMode(BlendMode::ALPHA);
	g_engine->m_renderer->BindTexture(nullptr);
	g_engine->m_renderer->DrawVertexArray((int) bgQuadVerts.size(), bgQuadVerts.data());

	g_engine->m_renderer->BindTexture(&textFont->GetTexture());
	g_engine->m_renderer->DrawVertexArray((int)consoleVerts.size(), consoleVerts.data());

	g_engine->m_renderer->BindTexture(&textFont->GetTexture());
	g_engine->m_renderer->DrawVertexArray((int)inputTextVerts.size(), inputTextVerts.data());

	if (m_insertionPointVisible)
	{
		std::vector<Vertex> inputCursorVerts;
		if ((int)inputTextVerts.size() > 0)
		{
			float textWidth = textFont->GetTextWidth(20.f, m_inputText.substr(0, m_insertionPoint), fontAspect);
			Vec2 inputCursorMinPosition = Vec2(inputTextVerts[0].m_pos.x + textWidth, inputTextVerts[0].m_pos.y);
			Vec2 inputCursorMaxPosition = Vec2(inputCursorMinPosition.x + 3.f, inputCursorMinPosition.y + 25.f);
			AddVertsForAABB2(inputCursorVerts, inputCursorMinPosition, inputCursorMaxPosition, INPUT_INSERTION_POINT, AABB2(0.f, 0.f, 1.f, 1.f));
		}
		else
		{
			AddVertsForAABB2(inputCursorVerts, Vec2(0.f, 0.f), Vec2(3.f, 25.f), INPUT_INSERTION_POINT, AABB2(0.f, 0.f, 1.f, 1.f));
		}

		g_engine->m_renderer->BindTexture(nullptr);
		g_engine->m_renderer->DrawVertexArray((int)inputCursorVerts.size(), inputCursorVerts.data());
	}
	
}

DevConsoleLine::DevConsoleLine(std::string const& text, int frameNumber, float timeStamp, Rgba8 color)
{
	m_text = text;
	m_frameNumber = frameNumber;
	m_timeStamp = timeStamp;
	m_color = color;
}
