//---------------------------------------------------------
// soundManager.h
// implementation of sound manager
// 
//  Author: Lai Jun Jie Clement ( junjieclement.lai@digipen.edu )
// 
//	Collaborators: 
// 
//---------------------------------------------------------
// MIT License
// 
// Copyright © 2025 DigiPen Institute of Technology
// 
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files(the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and /or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions :
// 
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
// 
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
//---------------------------------------------------------

#pragma once

/*  list of sound names XD cos i have goldfish memory
*
*	main menu grp is 0
*	in game grp is 1
*
*	gameBGM <-- for game back ground music
*	mmBGM <---- for main menu bgm
*
*/

class sound {
public:
	std::string strID;
	AEAudio audio;
	AEAudioGroup group;
	int grpID;

	sound(std::string strID, AEAudio audio, AEAudioGroup group, int grpID)
		: strID{ strID }, audio{ audio }, group{ group }, grpID{ grpID } {};
};

class soundManager {
public:
	std::vector<sound*> audiolist;
	float musicVol, gameVol;

	soundManager(float musicVol = 0, float gameVol = 0) : musicVol{ musicVol }, gameVol{ gameVol } {}
	~soundManager()
	{
		for (sound*& s : audiolist)
			delete s;
	}

	void saveToFile(float MVol, float GVol)
	{
		std::ofstream file("Assets/Audio.txt");
		if (!file)
		{
			//std::cerr << "Error writing file" << std::endl;
			return;
		}
		file << "music_volume=" << MVol << " ";
		file << "game_volume=" << GVol << " ";
		file.close();
	}

	void readFromFile()
	{
		std::ifstream file("Assets/Audio.txt");
		if (!file)
		{
			//std::cerr << "Error reading file" << std::endl;
			return;
		}
		std::string line;
		while (std::getline(file, line))
		{
			std::istringstream iss(line);
			std::string token;
			float Mvol = 0, Gvol = 0;

			while (iss >> token)
			{
				if (token.find("music_volume=") == 0)
					sscanf_s(token.c_str(), "music_volume=%f", &Mvol);
				else if (token.find("game_volume=") == 0)
					sscanf_s(token.c_str(), "game_volume=%f", &Gvol);
			}
			file.close();
			musicVol = Mvol;
			gameVol = Gvol;
		}
	}

	void load(const char* filename, std::string stringID, int groupID, bool is_bgm = 0)
	{
		AEAudio audio = AEAudioLoadSound(filename);
		if (is_bgm)
			audio = AEAudioLoadMusic(filename);

		AEAudioGroup grp = AEAudioCreateGroup();
		for (sound*& s : audiolist)
		{
			if (s->grpID == groupID)
				grp = s->group;
		}
		if (AEAudioIsValidAudio(audio) && AEAudioIsValidGroup(grp))
		{
			sound* validAudio = new sound(stringID, audio, grp, groupID);
			audiolist.push_back(validAudio);
		}
		else
			return;
	}

	// vol and pitch is 0 to 1 and loop 0 means play once 1 means twice and -1 means forever
	void play(std::string stringID, s32 loop = 0, float volume = 0.5f, float pitch = 1.0f)
	{
		for (sound*& s : audiolist)
		{
			if (s->strID == stringID)
				AEAudioPlay(s->audio, s->group, volume, pitch, loop);
		}
	}

	void play_group(int groupID, s32 loop = 0, float volume = 0.5f, float pitch = 1.0f)
	{
		for (sound*& s : audiolist)
		{
			if (s->grpID == groupID)
				AEAudioPlay(s->audio, s->group, volume, pitch, loop);
		}
	}

	AEAudioGroup* getGrpbyID(int groupID)
	{
		for (sound*& s : audiolist)
		{
			if (s->grpID == groupID)
				return &s->group;
		}
		return nullptr;
	}

	// volume is 0 to 1
	void setGroupVol(int groupID, float volume)
	{
		AEAudioGroup grp = { 0 };
		for (sound*& s : audiolist)
		{
			if (s->grpID == groupID)
				grp = s->group;
		}
		AEAudioSetGroupVolume(grp, volume);
	}

	void drawMusicSlider(f32 game_width, f32 game_height, f32 musicO_Len, AEVec2 musicTab, f32 musicTabR, AEGfxVertexList* rect_mesh)
	{
	// music audio slider inner
		AEMtx33 music_scale = { 0 };
		AEMtx33Scale(&music_scale, (game_width * 0.25f), (game_height * 0.03f));
		AEMtx33 music_translate = { 0 };
		AEMtx33Trans(&music_translate, 175.f, 60.f);
		AEMtx33 music_transform = { 0 };
		AEMtx33Concat(&music_transform, &music_translate, &music_scale);
		AEGfxSetTransform(music_transform.m);
		AEGfxSetColorToMultiply(0.15f, 0.15f, 0.15f, 1.0f);
		AEGfxMeshDraw(rect_mesh, AE_GFX_MDM_TRIANGLES);
		AEGfxSetColorToMultiply(1.f, 1.f, 1.f, 1.0f); // reset   
	// music audio slider outer
		AEMtx33 musicO_scale = { 0 };
		AEMtx33Scale(&musicO_scale, musicO_Len, (game_height * 0.03f));
		AEMtx33 musicO_translate = { 0 };
		AEMtx33Trans(&musicO_translate, musicTab.x - musicO_Len, musicTab.y);
		AEMtx33 musicO_transform = { 0 };
		AEMtx33Concat(&musicO_transform, &musicO_translate, &musicO_scale);
		AEGfxSetTransform(musicO_transform.m);
		AEGfxSetColorToMultiply(0.6f, 0.2f, 0.2f, 1.0f);
		AEGfxMeshDraw(rect_mesh, AE_GFX_MDM_TRIANGLES);
		AEGfxSetColorToMultiply(1.f, 1.f, 1.f, 1.0f); // reset
	// music audio slider tab
		AEMtx33 musicT_scale = { 0 };
		AEMtx33Scale(&musicT_scale, (game_width * 0.012f), (game_height * 0.05f));
		AEMtx33 musicT_translate = { 0 };
		AEMtx33Trans(&musicT_translate, musicTab.x, musicTab.y);
		AEMtx33 musicT_transform = { 0 };
		AEMtx33Concat(&musicT_transform, &musicT_translate, &musicT_scale);
		AEGfxSetTransform(musicT_transform.m);
		AEGfxSetColorToMultiply(musicTabR, 0.05f, 0.05f, 1.0f);
		AEGfxMeshDraw(rect_mesh, AE_GFX_MDM_TRIANGLES);
		AEGfxSetColorToMultiply(1.f, 1.f, 1.f, 1.0f); // reset
	}

	void drawGameSlider(f32 game_width, f32 game_height, f32 gameO_Len, AEVec2 gameTab, f32 gameTabR, AEGfxVertexList* rect_mesh)
	{
	// game audio slider inner
		AEMtx33 game_scale = { 0 };
		AEMtx33Scale(&game_scale, (game_width * 0.25f), (game_height * 0.03f));
		AEMtx33 game_translate = { 0 };
		AEMtx33Trans(&game_translate, 175.f, -125.f);
		AEMtx33 game_transform = { 0 };
		AEMtx33Concat(&game_transform, &game_translate, &game_scale);
		AEGfxSetTransform(game_transform.m);
		AEGfxSetColorToMultiply(0.15f, 0.15f, 0.15f, 1.0f);
		AEGfxMeshDraw(rect_mesh, AE_GFX_MDM_TRIANGLES);
		AEGfxSetColorToMultiply(1.f, 1.f, 1.f, 1.0f); // reset
	// game audio slider outer
		AEMtx33 gameO_scale = { 0 };
		AEMtx33Scale(&gameO_scale, gameO_Len, (game_height * 0.03f));
		AEMtx33 gameO_translate = { 0 };
		AEMtx33Trans(&gameO_translate, gameTab.x - gameO_Len, gameTab.y);
		AEMtx33 gameO_transform = { 0 };
		AEMtx33Concat(&gameO_transform, &gameO_translate, &gameO_scale);
		AEGfxSetTransform(gameO_transform.m);
		AEGfxSetColorToMultiply(0.6f, 0.2f, 0.2f, 1.0f);
		AEGfxMeshDraw(rect_mesh, AE_GFX_MDM_TRIANGLES);
		AEGfxSetColorToMultiply(1.f, 1.f, 1.f, 1.0f); // reset
	// game audio slider tab
		AEMtx33 gameT_scale = { 0 };
		AEMtx33Scale(&gameT_scale, (game_width * 0.012f), (game_height * 0.05f));
		AEMtx33 gameT_translate = { 0 };
		AEMtx33Trans(&gameT_translate, gameTab.x, gameTab.y);
		AEMtx33 gameT_transform = { 0 };
		AEMtx33Concat(&gameT_transform, &gameT_translate, &gameT_scale);
		AEGfxSetTransform(gameT_transform.m);
		AEGfxSetColorToMultiply(gameTabR, 0.05f, 0.05f, 1.0f);
		AEGfxMeshDraw(rect_mesh, AE_GFX_MDM_TRIANGLES);
		AEGfxSetColorToMultiply(1.f, 1.f, 1.f, 1.0f); // reset
	}

};
