#include "header.h"

Explotion::Explotion(float x, float y) {
	this->x = x;
	this->y = y;
	this->texture = explotion;
	this->radious = HEIGHT / 5 + 100;
	this->width = 32;   
	this->height = 32;  
	this->frame = 0;    
	this->frame_time = 0; 
}

void Explotion::Player_Collision(player* p) {
	//ecol.clear();
	//ecol.resize(enemies.size(), false);

	if ((p->x + 100 >= x) && (p->y + 100 >= y) && (x + 80 >= p->x) && (y + radious >= p->y) && (pcol == false)) {

		p->health -= dmg;
		std::cout << "Collition With Player: "<< p->x << p->y << std::endl;
		std::cout << "Player HP: " << p->health << std::endl;
		pcol = true;

	}
	/*for (int i = 0; i < enemies.size(); i++) {
     if ((enemies[i]->x + radious >= x) && (enemies[i]->y + radious >= y) && (x + radious >= enemies[i]->x) && (y + radious >= enemies[i]->y) && (ecol[i] == false)) {
		 //enemies[i]->health -= 2*dmg;
		 enemies[i]->takeDamage(2 * dmg);
		 std::cout << "Collition With Enemy" << std::endl;
		 ecol[i] = true;
	}
	}*/
	
}

void Explotion ::animate_explotion() {
		frame_time += 0.1f;
		if (frame_time >= animation_speed) {
			frame++;
			frame_time = 0;
			if (frame >= 16)
				frame = 0;
		}
      }

void Explotion::draw_explotion(SDL_Renderer *r) {
	int FRAME_WIDTH = this->width;
	int FRAME_HEIGHT = this->height;
	int col = frame % 4;
	int row = frame / 4;
	SDL_FRect src = { col * FRAME_WIDTH, row * FRAME_HEIGHT, FRAME_WIDTH, FRAME_HEIGHT };
	SDL_FRect dst = { x, y, radious, radious };
	SDL_RenderTexture(r, texture, &src, &dst);

}
	
