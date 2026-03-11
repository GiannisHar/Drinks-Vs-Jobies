#include "header.h"

PurplePaper::PurplePaper(float x, float y) :

	Enemy(x, y) {
	dx = 0.05;
	health = 50;
    texture = enemy_texture_purple;
    animation_speed = 11.0f;
};



void PurplePaper::animate() {
    frame_time += 0.1f;
    if (frame_time >= animation_speed) {
        frame++;
        frame_time = 0;
        if (frame >= 15)
            frame = 0;
    }
}

void PurplePaper::takeDamage(float dmg) {
    health -= dmg;
    //if (health <= 50 && health > 0)texture = enemy_texture_half;
    if (health <= 0) {
        //texture = enemy_texture_dead;
        dying = true;
        //alive = false;
        dx = 0;
        dy = 0;
        death_time = SDL_GetTicks();
        std::cout << "spawning explosion at " << x << " " << y << std::endl;
        auto e = std::make_unique<Explotion>(x-35,y-35);
        explotions.push_back(std::move(e));

        //frame = 0;
        //frame_time = 0;
        //animation_speed = 10.0f;
    }
}