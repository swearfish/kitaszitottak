/*
	FIXED by predator (2006-01-24)
		- Kilépéskor és scene törlésekor is meghívódik az onLeave ha az volt az aktív scene
*/

#include "afx.h"
#include "scenemgr.h"

using namespace Ogre;

CGameScene::~CGameScene()
{
	if(Registered)OGRE_EXCEPT(Ogre::Exception::ExceptionCodes::ERR_INTERNAL_ERROR,
		"Registered Scene can't be destroyed","CGameScene::~CGameScene()");
}

void CGameSceneManager::addScene(const std::wstring& Name, CGameScene* Scene)
{
	if (Scenes.count(Name)>0)
		OGRE_EXCEPT(Ogre::Exception::ExceptionCodes::ERR_INTERNAL_ERROR,
		"Duplicate Scene Name","CGameSceneManager::addScene");
	Scenes[Name]=Scene;
	Scene->Registered=true;
}

void CGameSceneManager::removeScene(const std::wstring& Name)
{
	SceneMap::iterator it = Scenes.find(Name);
	if (it != Scenes.end())
	{
		if (it->second == ActiveScene)
		{
			ActiveScene->OnLeave();
			ActiveScene = NULL;
			ActiveSceneName = L"Undefined";
		}
		it->second->Registered=false;
		Scenes.erase(it);
	}
}

CGameScene* CGameSceneManager::getScene(const std::wstring& Name)
{
	SceneMap::iterator it = Scenes.find(Name);
	if (it != Scenes.end())
		return it->second;
	else
		return NULL;
}

CGameSceneManager::CGameSceneManager()
{
	ActiveScene = NULL;
	ActiveSceneName = L"Undefined";
}

CGameSceneManager::~CGameSceneManager()
{
	if (ActiveScene)
		ActiveScene->OnLeave();
	for (SceneMap::iterator it = Scenes.begin(); it != Scenes.end(); ++it)
	{
		it->second->Registered = false;
		delete it->second;
	}
}

bool CGameSceneManager::GotoScene(const std::wstring& Name)
{
	SceneMap::iterator it = Scenes.find(Name);
	if (it == Scenes.end())
		return false;
	if (ActiveScene)
		ActiveScene->OnLeave();
	ActiveSceneName = it->first;
	ActiveScene = it->second;
	ActiveScene->OnEnter();
	return true;
}

void CGameSceneManager::MouseDown(int Btn)
{
	if (ActiveScene)
		ActiveScene->OnMouseDown(Btn);
}

void CGameSceneManager::MouseMove(float X, float Y, float dx, float dy)
{
	if (ActiveScene)
		ActiveScene->OnMouseMove(X, Y, dx, dy);
}

void CGameSceneManager::MouseUp(int Btn)
{
	if (ActiveScene)
		ActiveScene->OnMouseUp(Btn);
}

void CGameSceneManager::KeyUp(int Code)
{
	if (ActiveScene)
		ActiveScene->OnKeyUp(Code);
}

void CGameSceneManager::KeyDown(int Code)
{
	if (ActiveScene)
		ActiveScene->OnKeyDown(Code);
}

void CGameSceneManager::KeyPress(int Code, char Char, bool Alt, bool Ctrl, bool Shift)
{
	if (ActiveScene)
		ActiveScene->OnKeyPress(Code,Char,Alt,Ctrl,Shift);
}


void CGameSceneManager::Render(const FrameEvent& evt)
{
	if (ActiveScene)
		ActiveScene->OnRender(evt);
}

template<> CGameSceneManager* Singleton<CGameSceneManager>::ms_Singleton = 0;
CGameSceneManager* CGameSceneManager::getSingletonPtr(void)
{
    return ms_Singleton;
}
CGameSceneManager& CGameSceneManager::getSingleton(void)
{  
    assert( ms_Singleton );  return ( *ms_Singleton );  
}

