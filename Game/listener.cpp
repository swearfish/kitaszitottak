#include "afx.h"
#include "scenemgr.h"
#include "listener.h"
#include "ui/ui.h"

#include "universe/scenario.h"
#include "gamescene.h"
#include "soundengine.h"
#include "menu/mainmenu.h"
#include "menu/loading.h"
#include "menu/logo.h"
#include "menu/about.h"
#include "menu/options.h"
#include "menu/endscene.h"

using namespace Ogre;

CEGUI::MouseButton convertOgreButtonToCegui(int buttonID)
{
    switch (buttonID)
    {
    case MouseEvent::BUTTON0_MASK:
        return CEGUI::LeftButton;
    case MouseEvent::BUTTON1_MASK:
        return CEGUI::RightButton;
    case MouseEvent::BUTTON2_MASK:
        return CEGUI::MiddleButton;
    case MouseEvent::BUTTON3_MASK:
        return CEGUI::X1Button;
    default:
        return CEGUI::LeftButton;
    }
}

bool MyFrameListener::mShutdownRequested = false;

MyFrameListener::MyFrameListener(SceneManager *smgr, RenderWindow* win, Camera* cam, CEGUI::Renderer* renderer)
	: mGUIRenderer(renderer)
{
	gsmanager = CGameSceneManager::getSingletonPtr();
	gsmanager->addScene(L"GameScene",new GameScene(smgr));
	gsmanager->addScene(L"MainMenuScene",new MainMenuScene(smgr));
	gsmanager->addScene(L"LoadingScene",new LoadingScene(smgr));
	gsmanager->addScene(L"LogoScene",new LogoScene(smgr));
	gsmanager->addScene(L"AboutScene",new AboutScene(smgr));
	gsmanager->addScene(L"EndScene",new EndScene(smgr));
	//gsmanager->GotoScene(L"GameScene");
	//gsmanager->GotoScene(L"MainMenuScene");
	if (((OptionsScene*)gsmanager->getScene(L"OptionsScene"))->getNologo())
		gsmanager->GotoScene(L"MainMenuScene");
	else
		gsmanager->GotoScene(L"LogoScene");

	mEventProcessor = new EventProcessor();
	mEventProcessor->initialise(win);
	mEventProcessor->startProcessingEvents();
	mEventProcessor->addMouseMotionListener(this);
    mEventProcessor->addMouseListener(this);
	mEventProcessor->addKeyListener(this);

    mWindow = win;
}

MyFrameListener::~MyFrameListener()
{
	delete mEventProcessor;
}

void MyFrameListener::requestShutdown(void)
{
    mShutdownRequested = true;
	//delete gsmanager;
}

// Override frameStarted event to process that (don't care about frameEnded)
bool MyFrameListener::frameStarted(const FrameEvent& evt)
{
    if (mShutdownRequested)
        return false;
    if(mWindow->isClosed())
        return false;

	CGameSceneManager::getSingletonPtr()->Render(evt);
	//CEGUI::System::getSingleton().renderGUI();
	CEGUI::System::getSingleton().injectTimePulse(evt.timeSinceLastFrame);
	SoundEngine::getSingletonPtr()->Update();
	return true;
}

bool MyFrameListener::frameEnded(const FrameEvent& evt)
{
    if (mShutdownRequested)
        return false;
    return true;
}

void MyFrameListener::mouseMoved (MouseEvent *e)
{
    if (mShutdownRequested) return;
    CEGUI::System::getSingleton().injectMouseMove(
            e->getRelX() * mGUIRenderer->getWidth() * 4, 
            e->getRelY() * mGUIRenderer->getHeight() * 4 );
	CEGUI::Point p = GUI::getRoot()->screenToWindow(CEGUI::MouseCursor::getSingleton().getPosition());
	CGameSceneManager::getSingletonPtr()->MouseMove(p.d_x,p.d_y,e->getRelX(),e->getRelY());
    e->consume();
}

void MyFrameListener::mouseDragged (MouseEvent *e) 
{ 
    if (mShutdownRequested) return;
    mouseMoved(e);
}

void MyFrameListener::mousePressed (MouseEvent *e)
{
    if (mShutdownRequested) return;
    CEGUI::System::getSingleton().injectMouseButtonDown(
      convertOgreButtonToCegui(e->getButtonID()));
	CGameSceneManager::getSingletonPtr()->MouseDown(e->getButtonID());
    e->consume();
}

void MyFrameListener::mouseReleased (MouseEvent *e)
{
    if (mShutdownRequested) return;
    CEGUI::System::getSingleton().injectMouseButtonUp(
      convertOgreButtonToCegui(e->getButtonID()));
	CGameSceneManager::getSingletonPtr()->MouseUp(e->getButtonID());
    e->consume();
}

void MyFrameListener::mouseClicked(MouseEvent* e) {}
void MyFrameListener::mouseEntered(MouseEvent* e) {}
void MyFrameListener::mouseExited(MouseEvent* e) {}

void MyFrameListener::keyPressed(KeyEvent* e)
{
    if (mShutdownRequested) return;
    if(e->getKey() == KC_F10)
    {
        requestShutdown();
        e->consume();
        return;
    }

	CGameSceneManager::getSingletonPtr()->KeyPress(e->getKey(),e->getKeyChar(),
		e->isAltDown(),e->isControlDown(),e->isShiftDown());

    CEGUI::System::getSingleton().injectKeyDown(e->getKey());
	CEGUI::System::getSingleton().injectChar(e->getKeyChar());
    e->consume();
}

void MyFrameListener::keyReleased(KeyEvent* e)
{
    if (mShutdownRequested) return;
	CEGUI::System::getSingleton().injectKeyUp(e->getKey());
	CGameSceneManager::getSingletonPtr()->KeyUp(e->getKey());
	e->consume();
}
void MyFrameListener::keyClicked(KeyEvent* e) 
{
    if (mShutdownRequested) return;
	CGameSceneManager::getSingletonPtr()->KeyDown(e->getKey());
	// Do nothing
	e->consume();
}
