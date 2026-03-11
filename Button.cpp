#include "header.h";

Button::Button(float x,float y,int w,int h,int FRAME_WIDTH, int FRAME_HEIGHT,SDL_Texture* text) {
	this->x = x;
	this->y = y;
	this->width = w;
	this->height = h;
	this->rect = { x,y,(float)w,(float)h};
	this->FRAME_WIDTH = FRAME_WIDTH;
	this->FRAME_HEIGHT = FRAME_HEIGHT;
	this->texture = text;
}

void Button::draw_button(SDL_Renderer *r) {
	SDL_FRect src = { 0,0, FRAME_WIDTH, FRAME_HEIGHT };
    SDL_FRect dst = { x, y, width, height };
    SDL_RenderTexture(r, texture, &src, &dst);
}



