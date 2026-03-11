#include "header.h"

Enemy::Enemy(float x, float y) {
    this->x = x;
    this->y = y;
    this->dx = 0.01;
    this->dy = 0.01;
    this->fx = false;
    this->fy = false;
    this->health = 100;
    this->alive = true;
    this->dying = false;
    this->frame = 0;
    this->frame_time = 0;
    this->texture = enemy_texture;
    this->width = 32;
    this->height = 32;
}

void Enemy::move() {
    x -= dx;
    if (x < 0) { x = 0; fx = !fx; }
    if (x > WIDTH - EWH) { x = WIDTH - EWH; fx = !fx; }
}

void Enemy::animate() {
    frame_time += 0.1f;
    if (frame_time >= animation_speed) {
        frame++;
        frame_time = 0;
        if (frame >= 15)
            frame = 0;
    }
}


void Enemy::takeDamage(float dmg) {
    health -= dmg;
    if (health <= 50 && health > 0)texture = enemy_texture_half;
    if (health <= 0) { 
        texture = enemy_texture_dead;
        dying = true;
        //alive = false;
        death_time = SDL_GetTicks();  
        frame = 0;                    
        frame_time = 0;
        animation_speed = 10.0f;
        dx = 0;
        dy = 0;
    }
}

void Enemy::draw(SDL_Renderer* r) {
    //int FRAME_WIDTH = 32;
    //int FRAME_HEIGHT = 32;
    int FRAME_WIDTH = this->width;
    int FRAME_HEIGHT = this->height;
    int col = frame % 4;
    int row = frame / 4;
    SDL_FRect src = { col * FRAME_WIDTH, row * FRAME_HEIGHT, FRAME_WIDTH, FRAME_HEIGHT };
    SDL_FRect dst = { x, y, EWH, EWH };
    SDL_RenderTexture(r, texture, &src, &dst);
}

