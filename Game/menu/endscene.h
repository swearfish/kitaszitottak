#ifndef __ENDSCENE_H__
#define __ENDSCENE_H__

#include "../scenemgr.h"

class EndScene: public CGameScene
{
private:
	CEGUI::Imageset *iEnd;
	CEGUI::Window *EndMain;
	CEGUI::StaticImage *EndImg;
	bool iswin;
public:
	EndScene(SceneManager *SceneMan):CGameScene(SceneMan)	{iswin = false;}
	void OnEnter();
	void OnLeave();
	void OnMouseDown(int Btn);
	void OnMouseMove(float X, float Y, float dx, float dy);
	void OnMouseUp(int Btn);
	void OnKeyPress(int Code, char Char, bool Alt, bool Ctrl, bool Shift);
	void OnRender(const FrameEvent& evt);
	void setWin(bool win){iswin = win;}
};

#endif