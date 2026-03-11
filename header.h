#pragma once

#include <iostream>
#include <windows.h>
#include <algorithm> 
#include <vector>

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#define SDL_FLAGS (SDL_INIT_VIDEO | SDL_INIT_AUDIO)
#define gfail EXIT_FAILURE
#define gsucc EXIT_SUCCESS
#define WIDTH 1200
#define HEIGHT 800
#define LANES 5
#define LANE_HEIGHT HEIGHT/LANES
#define EWH 80
#define BAR_WIDTH 200
#define BAR_HEIGHT 20

extern SDL_Texture* enemy_texture;
extern SDL_Texture* enemy_texture_half;
extern SDL_Texture* enemy_texture_dead;
extern SDL_Texture* enemy_texture_purple;
extern SDL_Texture* enemy_texture_green;
extern SDL_Texture* explotion;
extern SDL_Texture* backround;
extern SDL_Texture* beer_drop;
extern SDL_Texture* find_job;//62 12
extern SDL_Texture* fight_job;//62 12
extern SDL_Texture* pause_backround;

//extern SDL_Texture* job_button;

enum Side {
	NONE, TOP, BOTTOM, LEFT, RIGHT
};

enum Zones {
	ZONE1 = HEIGHT / 5 / 2,
	ZONE2 = 2 * HEIGHT / 5 - HEIGHT / 5 / 2,
	ZONE3 = 3 * HEIGHT / 5 - HEIGHT / 5 / 2,
	ZONE4 = 4 * HEIGHT / 5 - HEIGHT / 5 / 2,
	ZONE5 = 5 * HEIGHT / 5 - HEIGHT / 5 / 2
};

enum Enemy_Kinds {
	JOB_APPLICATION = 1,
	PURPLE_JOB_APPLICATION = 2,
	GREEN_JOB_APPLICATION = 3,
	JOB_APPLICATION_BOOK = 4,
};

enum GAME_STATE {
	INLEVEL = 0,
	STOPPED_LEVEL = 1,
	WON_LEVEL = 2,
	LOST_LEVEL = 3,
	MENU = 4,
	SETTINGS = 5,

};

struct Game {
	SDL_Window* window;
	SDL_Renderer* renderer;
	GAME_STATE game_state = MENU;
};

struct player {
	float x, y;
	float dx, dy;
	float fx, fy;
	float health;
	SDL_Texture* texture;
	bool alive = 1;
	bool fired;
	Uint64 shoot_time = 0;
	int frame =0;
	float frame_time = 0;
	bool shooting = false;
};

struct enemy {
	float x, y;
	float dx, dy; 
	bool fx, fy;
	float health;
	bool alive;
	int frame; //pame gia sprites giati gamaw
	float frame_time; //timer gia to poso suxna prepei na kanei to animation
	SDL_Texture* texture;

};

struct projectile {
	float x, y;
	float dx, dy;
	float fx, fy; 
	float damage;
	bool active;
	int frame = 0;
	float frame_time = 0;
};



class Enemy {
public:
	float x, y;
	float dx, dy;
	bool fx, fy;
	float health;
	bool alive;
	bool dying;
	Uint64 death_time = 0;
	int frame;
	float frame_time;
	SDL_Texture* texture;
	int width, height;
	float animation_speed = 22.0f;

	Enemy(float x, float y);
	virtual void move();
	virtual void animate();
	virtual void takeDamage(float dmg);
	virtual void draw(SDL_Renderer* r);
};

struct ImageInfo {
	SDL_Texture* tex;
	Enemy_Kinds kind;
};

class PurplePaper : public Enemy {
public:
	PurplePaper(float x, float y);
	void animate() override;
	void takeDamage(float dmg) override;
};

class GreenPaper : public Enemy {
public:
	GreenPaper(float x, float y);
	void animate() override;
	void takeDamage(float dmg) override;
};

class Explotion {
public:
	float x;
	float y;
	int width, height = 32;
	int radious;
	Uint64 explotion_time = 0;
	SDL_Texture* texture;
	float animation_speed = 10.0f;
	float dmg = 50;
	float frame_time;
	int frame;
	bool pcol = false;


	Explotion(float x, float y);
	void Player_Collision(player* p);
	void animate_explotion();
	void draw_explotion(SDL_Renderer* r);
};


extern std::vector<projectile> proj_array;
//std::vector<Enemy> enemies;
extern std::vector<std::unique_ptr<Enemy>> enemies;
extern std::vector<std::unique_ptr<Explotion>> explotions;


class Button {
  public:
	float x, y;
	int width, height;
	bool hover = false;
	SDL_Texture* texture;
	SDL_FRect rect;
	int frame = 0;
	int FRAME_WIDTH;
	int FRAME_HEIGHT;

	Button(float x, float y, int w, int h, int FRAME_WIDTH, int FRAME_HEIGHT, SDL_Texture* text);
	void draw_button(SDL_Renderer* r);
};