#include "header.h"

GreenPaper::GreenPaper(float x, float y) :

    Enemy(x, y) {
    dx = 0.01;
    health = 500;
    texture = enemy_texture_green;
    animation_speed = 11.0f;
};
void GreenPaper::animate() {
    frame_time += 0.1f;
    if (frame_time >= animation_speed) {
        frame++;
        frame_time = 0;
        if (frame >= 15)
            frame = 0;
    }
}

void GreenPaper::takeDamage(float dmg) {
    health -= dmg;
    //if (health <= 50 && health > 0)texture = enemy_texture_half;
    if (health <= 0) {
        //texture = enemy_texture_dead;
        dying = true;
        //alive = false;
        dx = 0;
        dy = 0;
    }
}