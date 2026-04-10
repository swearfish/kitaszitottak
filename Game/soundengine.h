/*
	game/soundengine.h

	Copyright (c) 2006. Swearfish Studios
	Written by Balint Farago
*/

#ifndef __SOUNDENGINE_H__
#define __SOUNDENGINE_H__

//The Allmighty Sound Engine (csak egy wrapper az fmodhoz :)
//Kell hozzá az Fmod.dll és linkelni kell a fmodvc.lib-et
using namespace Ogre;



/*class SoundListener
{
public:
	//a zene lejátszásának végén hívódik meg
	virtual void onMusicEnded(){}
	virtual void onMusicLoaded(){}
};*/

class SoundEngine;

class SoundSample
{
private:
	FSOUND_SAMPLE *Sample;
	int SampleHandle;
	int SampleVol;
	void PlaySample(FSOUND_SAMPLE* s, bool startpaused);
	friend class SoundEngine;
public:
	SoundSample(int vol):Sample(NULL),SampleHandle(-1), SampleVol(vol){}
	~SoundSample();
	void Stop();
	void Play(bool startpaused = false);
	void Pause();
	bool isPlaying();
	//pozíció és sebesség
	void set3DAttributes(const Vector3& Position, const Vector3& Vel);
	//min távolságon belül max hangereje van a hangnak, azon kívül maxig csökken
	void setMinMaxDistance(float min, float max);
	void setVol(int vol);
	int getVol(){return SampleVol;}
};

class SoundEngine: public Singleton<SoundEngine>{
private:
	typedef std::map<std::string, FSOUND_SAMPLE*> SampleMap;
	typedef std::vector<std::string> PlayListVector;
	FSOUND_STREAM* Music;
	int MusicHandle;
	bool inited;
	//SoundListener* listener;
	int SampleDefaultVol;
	int MusicVol;
	int CurrentMusic;
	bool NeedReload;
	int Fadecnt;
	int JumpDest;
	SampleMap Samples,Files;
	PlayListVector PlayList;
	int getNextTrack();
	bool hw3d;
public:
	//FIXME: hax :)
	float bulletmin,bulletmax,expmin,expmax,adjusty,adjustz;
	SoundEngine():Music(NULL),
		MusicHandle(-1),inited(false),SampleDefaultVol(255),MusicVol(255),CurrentMusic(-1), 
		NeedReload(false),Fadecnt(-1),JumpDest(-1){}
	~SoundEngine();
    static SoundEngine& getSingleton(void);
    static SoundEngine* getSingletonPtr(void);
	void Initialize();
	void Finalize();
	
	void AddtoPlayList(const std::string& Filename);
	void ClearPlayList();

	void JumpToTrack(int tracknum, bool NeedFade);
	void JumpToTrack(const std::string& TrackName, bool NeedFade);
	void PlayMusic(bool Fade = false);
	void StopMusic();
	void PauseMusic();
	//framenként frissíteni kell
	void Update();
	//a 3ds hallgató pozíciója és iránya
	void setListener(const Vector3& Position, const Vector3& Vel, const Vector3& Forward, const Vector3& Up);
	//a távolságot ezzel szorzóval szorozza az engine
	void setDistanceFactor(float factor);
	//a doppler effect aránya (0 kikapcsolja)
	void setDopplerFactor(float factor);
	//elhalkulás faktor(alapból 1), a nagyobb értéknél gyorsabban halkul
	void setRolloffFactor(float factor);

	//hangeffekt betöltése (wav,ogg,mp3,stb)
	//miután betöltöttünk egy effektet a Name-el hivatkozhatunk rá
	bool LoadSample(const std::string& Filename, const std::string& Name, bool is3D);

	//lefogala egy SoundSample objektumot, amit nekünk kell felszabadítani
	//az éppen lejátszás alatt lévõ hagot a visszaadott objektumon keresztül lehet manipulálni
	SoundSample* PlaySample(const std::string& Name, bool startpaused = false);
	void PlayAndForget(const std::string& Name,const Vector3& Pos, float min, float max);

	//void setListener(SoundListener* ls){listener = ls;}
	//SoundListener *getListener(){return listener;}

	//0-hangtalan 255-teljes hangerõ
	void setMasterVol(int vol);
	int getMasterVol();
	void setMusicVol(int vol);
	int getMusicVol(){return MusicVol;}
	void setSampleDefaultVol(int vol){SampleDefaultVol = vol;}
	int getSampleDefaultVol(){return SampleDefaultVol;}
	void LoadCfg(const std::string& Filename);

};

#endif