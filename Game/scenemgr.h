/*
	game/scenemgr.h

	Copyright (c) 2006. Swearfish Studios
	Written by Balint Farago
*/

#ifndef __SCENEMGR_H__
#define __SCENEMGR_H__

using namespace Ogre;

class CGameSceneManager;

class CGameScene{
protected:
	Ogre::SceneManager *SceneMgr;
	bool Registered;
	friend class CGameSceneManager;
public:
	CGameScene(SceneManager *SceneMan){	Registered = false;	SceneMgr = SceneMan;	}
	virtual ~CGameScene();
	virtual void OnEnter() {};
	virtual void OnLeave() {};
	virtual void OnMouseDown(int Btn) {}
	virtual void OnMouseMove(float X, float Y, float dx, float dy) {}
	virtual void OnMouseUp(int Btn) {}
	virtual void OnKeyDown(int Code) {}
	virtual void OnKeyUp(int Code) {}
	virtual void OnKeyPress(int Code, char Char, bool Alt, bool Ctrl, bool Shift) {}
	virtual void OnRender(const FrameEvent& evt) {};
};

class CGameSceneManager: public Singleton<CGameSceneManager>{
private:
	typedef std::map<std::wstring, CGameScene*> SceneMap;
	SceneMap Scenes;
	CGameScene* ActiveScene;
	std::wstring ActiveSceneName;
public:
	CGameSceneManager();
	~CGameSceneManager();
    static CGameSceneManager& getSingleton(void);
    static CGameSceneManager* getSingletonPtr(void);

	void addScene(const std::wstring& Name, CGameScene* Scene);
	void removeScene(const std::wstring& Name);
	CGameScene* getScene(const std::wstring& Name);
	CGameScene* getActiveScene()
	{	return ActiveScene;	}
	const std::wstring& getActiveSceneName()
	{	return ActiveSceneName;	}

	bool GotoScene(const std::wstring& Name);
	void MouseDown(int Btn);
	void MouseMove(float X, float Y, float dx, float dy);
	void MouseUp(int Btn);
	void Render(const FrameEvent& evt);
	void KeyDown(int Code);
	void KeyUp(int Code);
	void KeyPress(int Code, char Char, bool Alt, bool Ctrl, bool Shift);
};

#endif