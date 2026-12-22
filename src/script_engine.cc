#include "script_engine.hh"

ScriptEngine::ScriptEngine(GameStateSaveImage * image)
{
    save = image;
    scene = nullptr;
    event_context = 0;
}

ScriptEngine::ScriptEngine(GameStateSaveImage * image, GameScene * current_scene)
{
    save = image;
    scene = current_scene;
    event_context = 0;
}

void ScriptEngine::LoadById(int id, int context_value)
{
    Load(gEventScriptTable[id]);
    event_context = context_value;
}

void ScriptEngine::SetScene(GameScene * current_scene)
{
    scene = current_scene;
}

void ScriptEngine::ClearScene()
{
    scene = nullptr;
}

void ScriptEngine::Push(i32 value)
{
    stack.Push(value);
}

#include FOMT_TEXT_INCLUDE(script_engine.cc)
