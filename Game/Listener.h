#ifndef __LISTENER_H__
#define __LISTENER_H__

using namespace Ogre;

class MyFrameListener: public FrameListener, public KeyListener, 
	public MouseMotionListener, public MouseListener
{
protected:
    CEGUI::Renderer* mGUIRenderer;
    EventProcessor* mEventProcessor;
    static bool mShutdownRequested;
    Camera* mCamera;
    RenderWindow* mWindow;
	CGameSceneManager* gsmanager;

public:
    MyFrameListener(SceneManager *smgr, RenderWindow* win, Camera* cam, CEGUI::Renderer* renderer);
	virtual ~MyFrameListener();
    static void requestShutdown(void);
    bool frameStarted(const FrameEvent& evt);
    bool frameEnded(const FrameEvent& evt);
    void mouseMoved (MouseEvent *e);
    void mouseDragged (MouseEvent *e); 
    void mousePressed (MouseEvent *e);
    void mouseReleased (MouseEvent *e);
	void mouseClicked(MouseEvent* e);
	void mouseEntered(MouseEvent* e);
	void mouseExited(MouseEvent* e);
    void keyPressed(KeyEvent* e);
	void keyReleased(KeyEvent* e);
	void keyClicked(KeyEvent* e);
};

#endif
