#include "header.h"
#include "Widgets.h"







void create_projectile(struct projectile* proj, struct player* p);
void quit_game(struct Game* g);
bool init_game(struct Game* g, player* p);
void update_player(struct player* p, const bool* keys);
void draw_player(SDL_Renderer* r, struct player* p);
void collition(struct player* p, Enemy* e);
void move_projectile(struct projectile* proj);
void draw_projectiles(SDL_Renderer* r);
void runner(struct Game* g, struct player* p);
void draw_lanes(SDL_Renderer* r);
void spawn_enemy(Zones z,Enemy_Kinds kind);
void draw_enemies(SDL_Renderer* r);
void update_enemies();
void enemy_shot(Enemy* e);
struct ImageInfo randomize_kind();
void update_explotions(struct player *p);
void draw_explotions(SDL_Renderer* r);
void animate_projectiles();
void draw_bar(SDL_Renderer* r, struct player* p);
GAME_STATE get_state(struct Game* g);
void setState(struct Game* g, GAME_STATE STATE);
void draw_menu(SDL_Renderer* r);


SDL_Texture* enemy_texture;
SDL_Texture* enemy_texture_half;
SDL_Texture* enemy_texture_dead;
SDL_Texture* enemy_texture_purple;
SDL_Texture* enemy_texture_green;
SDL_Texture* explotion;
SDL_Texture* backround;
SDL_Texture* beer_drop;
SDL_Texture* find_job;
SDL_Texture* fight_job;
SDL_Texture* pause_backround;


std::vector<projectile> proj_array;
//std::vector<Enemy> enemies;
std::vector<std::unique_ptr<Enemy>> enemies;
std::vector<std::unique_ptr<Explotion>> explotions;

bool init_game(struct Game* g, player *p) {
    if (!SDL_Init(SDL_FLAGS)) {
        std::cerr << "Error Initializing SDL3: " << SDL_GetError() << std::endl;
        int message = MessageBoxA(0, "Cant Open App", "Error", 0);
        return false;
     }

    g->window = SDL_CreateWindow("NGAGame", WIDTH, HEIGHT, 0);
    if (!g->window) {
       std::cerr << "Error Starting The Main Window: " << SDL_GetError() << std::endl;
       return false; 
    }
    g->renderer = SDL_CreateRenderer(g->window, NULL);
    if (!g->renderer) {
        std::cerr << "Error Create The Renderer: " << SDL_GetError() << std::endl;
        return false;
    }

    p->texture = IMG_LoadTexture(g->renderer, "Beer.png");
    if (!p->texture) {
        std::cerr << "Error loading texture: " << SDL_GetError() << std::endl;
        return false;
    }
    
    enemy_texture = IMG_LoadTexture(g->renderer, "job_application.png");
    enemy_texture_half = IMG_LoadTexture(g->renderer, "job_application_half.png");
    enemy_texture_dead = IMG_LoadTexture(g->renderer, "job_application_dead.png");
    enemy_texture_purple = IMG_LoadTexture(g->renderer, "job_application_purple.png");
    enemy_texture_green = IMG_LoadTexture(g->renderer, "green_job_application.png");
    explotion = IMG_LoadTexture(g->renderer, "Explotion.png");
    backround = IMG_LoadTexture(g->renderer, "Lawn.png");
    beer_drop = IMG_LoadTexture(g->renderer, "BeerDrop.png");  
    find_job = IMG_LoadTexture(g->renderer, "find_job.png");
    fight_job = IMG_LoadTexture(g->renderer, "fight_job.png");
    pause_backround = IMG_LoadTexture(g->renderer, "PauseBackround.png");

    start_button.texture = fight_job;
    leave_button.texture = find_job;
    return true;

}

void quit_game(struct Game *g) { 
    if (g->window) {
      SDL_DestroyWindow(g->window);
      g->window = NULL;
    }

    if (g->renderer) {
        SDL_DestroyRenderer(g->renderer);
        g->renderer= NULL;
    }
    
    SDL_Quit(); 
}

void update_player(struct player *p, const bool* keys) {
    if (keys[SDL_SCANCODE_W]) { p->y -= p->dy; p->fy = true; }
    if (keys[SDL_SCANCODE_S]) { p->y += p->dy; p->fy = false; }
    if (keys[SDL_SCANCODE_A]) { p->x -= p->dx; p->fx = false; }
    if (keys[SDL_SCANCODE_D]) { p->x += p->dx; p->fx = true; }
    if (keys[SDL_SCANCODE_F]) {
        if(!p->fired)p->shooting = true;
        
        if (proj_array.size() < 100 && !p->fired) {
            projectile proj = { 0,0,0,0,0,0,0 };
            create_projectile(&proj, p);
            proj_array.push_back(proj);
            p->fired = true;
        }
        
    }
    else {
        p->shooting = false;
        p->fired = false;
        p->frame = 0;
    }

    if (p->x < 0) p->x = 0;
    if (p->y < 0) p->y = 0;
    if (p->x > WIDTH - 40) p->x = WIDTH - 40; //eisai megaluteros apo to width - ton pextu teliwses malaka 
    if (p->y > HEIGHT - 40) p->y = HEIGHT - 40;//paromia
    if (p->x > WIDTH/4 - 40) p->x = WIDTH/4 - 40; 
}

void draw_player(SDL_Renderer *r, struct player *p) {
    int FRAME_WIDTH = 64;
    int FRAME_HEIGHT = 64;
    int col = p->frame % 4;
    int row = p->frame / 4;
    SDL_FRect src = { col * FRAME_WIDTH, row * FRAME_HEIGHT, FRAME_WIDTH, FRAME_HEIGHT };
    SDL_FRect dst = { p->x, p->y, 120, 120 };
    SDL_RenderTexture(r, p->texture, &src, &dst);
}
void animate_player(struct player* p) {
    if (!p->shooting || !p->fired) return;

    p->frame_time += 0.1f;
    if (p->frame_time >= 2.0f) {
        p->frame++;
        p->frame_time = 0;
        if (p->frame >= 16) {
           p->frame = 0;
           p->shooting = false;
        }
            
    
    }
}

void spawn_enemy(Zones z,Enemy_Kinds kind) {
    switch (kind) {
    case PURPLE_JOB_APPLICATION:{
        auto p = std::make_unique<PurplePaper>(WIDTH + 280, z);
        enemies.push_back(std::move(p));

        break;
    }
    case GREEN_JOB_APPLICATION: {
        auto g = std::make_unique<GreenPaper>(WIDTH + 280, z);
        enemies.push_back(std::move(g));

        break;
    }
    default: {
        auto e = std::make_unique<Enemy>(WIDTH + 280, z);
        enemies.push_back(std::move(e));
        break;
    }
    }
   
    
    
}

void draw_enemies(SDL_Renderer *r) {
    for (auto& e : enemies) {
        e->draw(r);
    }
}


void update_enemies() {
    for (int i = 0; i < enemies.size(); i++) {
        if (enemies[i]->dying && enemies[i]->alive ) {
            enemies[i]->animate();
            if (SDL_GetTicks() - enemies[i]->death_time > 130) {
                //enemies.erase(enemies.begin() + i);
                //i--;
                enemies[i]->alive = false;
            }
            continue;
        }
        if (!enemies[i]->alive) {
            enemies.erase(enemies.begin() + i);
            i--;
            continue;
        }

        enemies[i]->move();
        enemies[i]->animate();
       
    }
}

void update_explotions(struct player *p) {
    for (int i = 0; i < explotions.size(); i++) {
        explotions[i]->animate_explotion();
        explotions[i]->Player_Collision(p);
        if (explotions[i]->frame >= 15) {  
            explotions.erase(explotions.begin() + i);
            i--;
        }
    }
}

void draw_explotions(SDL_Renderer* r) {
    for (auto& ex : explotions) {
        ex->draw_explotion(r);
    }
}


void collition(struct player *p, Enemy *e) {
    if( (p->x + EWH-20>= e->x) && (p->y + 120 >= e->y) && (e->x + EWH >= p->x) && (e->y + EWH >= p->y)) {
        p->health -= 30;
        e->takeDamage(e->health);
        e->alive = false;
        //find overaps -> kata poso ta pixels einai skata

        /*float overlap_left = (p->x + 40) - e->x;
        float overlap_right = (e->x + 40) - p->x;   
        float overlap_top = (p->y +40) - e->y;    
        float overlap_bottom = (e->y + 40) - p->y;    

        float min = overlap_left;
        Side side = LEFT;

        if (overlap_right < min) { min = overlap_right;  side = RIGHT; }
        if (overlap_top < min) { min = overlap_top;    side = TOP; }
        if (overlap_bottom < min) { min = overlap_bottom; side = BOTTOM; }

        if (side == LEFT) { e->fx = true; p->x = e->x - 40;  } 
        if (side == RIGHT) { e->fx = false;  p->x = e->x + 40; } 
        if (side == TOP) { e->fy = false; p->y = e->y - 40;  } 
        if (side == BOTTOM) { e->fy = true; p->y = e->y + 40;  } */



        //e->fx = !e->fx;
        //e->fy = !e->fy;
        //p->x - 40;
        //p->y - 40;
    }
}

void enemy_shot(Enemy *e) {
    for (int i = 0; i<proj_array.size();i++) {

        if (!proj_array[i].active || e->dying || !e->alive) continue;
       
    if ((proj_array[i].x + 30 >= e->x && proj_array[i].active)
        && (proj_array[i].y + 30 >= e->y)
        && (e->x + EWH >= proj_array[i].x)
        && (e->y + EWH >= proj_array[i].y)) {

        e->takeDamage(proj_array[i].damage);
        //proj_array[i].hit = true;
        proj_array[i].active = false;
        proj_array.erase(proj_array.begin() +  i);
        i--;
        return;
        
     }
   }
}



void create_projectile(struct projectile* proj, struct player* p) {
    proj->x = p->x + EWH;
    proj->y = p->y;
    proj->active = true;
    proj->dx = 0.1;
    proj->dy = 0.1;
    proj->damage = 10;
}

void move_projectile(struct projectile *proj) {
    if (proj->active) {
       proj->x += proj->dx;
       if (proj->x > WIDTH + 40) {
       proj->active = false;
     }
  }
  

      
    
    
    
}

void animate_projectiles() {
    for (int i = 0; i < proj_array.size(); i++) {
        proj_array[i].frame_time += 0.1f;
        if (proj_array[i].frame_time >= 10.f) {
            proj_array[i].frame++;
            proj_array[i].frame_time = 0;
            if (proj_array[i].frame >= 15)
                proj_array[i].frame = 0;
        }
    }
}

void move_projectiles() {
    for (int i = 0; i < proj_array.size(); i++) {
        move_projectile(&proj_array[i]);
        if (!proj_array[i].active) {  
            proj_array.erase(proj_array.begin() + i);
            i--;
        }
    }
}


void draw_projectiles(SDL_Renderer* r) {

    for (int i = 0; i < proj_array.size(); i++) {

       if (proj_array[i].active) {
           int FRAME_WIDTH = 32;
           int FRAME_HEIGHT = 32;
           int col = proj_array[i].frame % 4;
           int row = proj_array[i].frame / 4;
           SDL_FRect src = { col * FRAME_WIDTH, row * FRAME_HEIGHT, FRAME_WIDTH, FRAME_HEIGHT };
           SDL_FRect dst = { proj_array[i].x,proj_array[i].y, 30, 30 };
           SDL_RenderTexture(r, beer_drop, &src, &dst);
    }


    }
    
    
}

Zones randomize() {
    int random = rand() % 5;
    switch (random) {
    case 0: 
        return ZONE1;
    case 1:
        return ZONE2;
    case 2:
        return ZONE3;
    case 3:
        return ZONE4;
    case 4:
        return ZONE5;
    }
}

struct ImageInfo randomize_kind() {
    int random = rand() % 3;
    switch (random) {
    case 0:
        return { enemy_texture_purple,PURPLE_JOB_APPLICATION};
    case 1:
        return { enemy_texture_purple,GREEN_JOB_APPLICATION };
    default:
        return { enemy_texture,JOB_APPLICATION};
    }
}

GAME_STATE get_state(struct Game *g) {
    return g->game_state;
}

void setState(struct Game* g, GAME_STATE STATE) { //hahahahha flutter se gamaw 
    g->game_state = STATE;
}

void handle_button(Button* b, SDL_Event* e, struct Game* g)
{
    if (e->type == SDL_EVENT_MOUSE_BUTTON_DOWN &&
        e->button.button == SDL_BUTTON_LEFT)
    {
        float x = e->button.x;
        float y = e->button.y;
        if (x > b->rect.x &&
            x < b->rect.x + b->rect.w &&
            y > b->rect.y &&
            y < b->rect.y + b->rect.h)
        {
            g->game_state = INLEVEL;
        }
    }
}

//runner ( search: kourades ) --> tora to briskw
void runner(struct Game* g,struct player *p) {
    
    SDL_Event event;
    bool running = true;
    Uint64 last_spawn = SDL_GetTicks();
    while (running) {
        GAME_STATE gstate = get_state(g);
        switch(gstate){
        case MENU:{
            while (SDL_PollEvent(&event)) {
                if (event.type == SDL_EVENT_QUIT)
                    running = false;      

            handle_button(&start_button, &event, g);
            }
            SDL_RenderClear(g->renderer);
            SDL_FRect rect = { 0,0,WIDTH,HEIGHT };
            SDL_RenderTexture(g->renderer, backround, NULL, &rect);
            start_button.draw_button(g->renderer);
            leave_button.draw_button(g->renderer);
            SDL_RenderPresent(g->renderer);           
            break;
            }           
        case INLEVEL:

            Uint64 now = SDL_GetTicks();
            if (now - last_spawn >= 5000) {
                Zones z = randomize();
                ImageInfo info = randomize_kind();
                spawn_enemy(z, info.kind);
                last_spawn = now;
            }
            while (SDL_PollEvent(&event)) {
                if (event.type == SDL_EVENT_QUIT)
                    running = false;
                if (event.type == SDL_EVENT_KEY_DOWN) {
                    if (event.key.key == SDLK_ESCAPE) {
                        //running = false;
                            g->game_state = MENU;
                    }
                }
            }
            //SDL_SetRenderDrawColor(g->renderer, 30, 30, 30, 255);
            SDL_RenderClear(g->renderer);
            const bool* keys = SDL_GetKeyboardState(NULL); //pare ta keys to plhktrologiou 
            draw_lanes(g->renderer);
            update_player(p, keys);
            animate_player(p);
            draw_player(g->renderer, p);
            move_projectiles();
            animate_projectiles();
            for (auto& e : enemies) {
                collition(p, e.get());
                enemy_shot(e.get());
            }

            update_explotions(p);
            draw_explotions(g->renderer);

            update_enemies();
            draw_enemies(g->renderer);

            draw_bar(g->renderer, p);

            draw_projectiles(g->renderer);
            SDL_RenderPresent(g->renderer);
            break;
        }
    }

    
}

int main()
{
    struct Game g = { 0 };
    struct player p = { 0,0,0.1,0.1,0,0,100,};
    //struct enemy e = { 100,105,0.01,0.01,1,0,100 };
    //memset(&g, 0,sizeof(g));
    //ZeroMemory(&g,sizeof(g));
    if (init_game(&g,&p)) {
      spawn_enemy(ZONE1,JOB_APPLICATION);
      spawn_enemy(ZONE2,JOB_APPLICATION);
      spawn_enemy(ZONE3,PURPLE_JOB_APPLICATION);
        runner(&g,&p);

        quit_game(&g);
        return gsucc;
    }

    return gfail;
    

    

   
    

  
}

void draw_lanes(SDL_Renderer *r) {
    //SDL_SetRenderDrawColor(r, 255, 255, 255, 255);
    SDL_FRect rect = { 0,0,WIDTH,HEIGHT };
    SDL_RenderTexture(r, backround, NULL, &rect);
    /*for (int i = 0; i < LANES; i++) {
        SDL_RenderLine(r,0,i*LANE_HEIGHT,WIDTH,i*LANE_HEIGHT);
    }
    int ZONE_HEIGHT = HEIGHT / 5;
    SDL_SetRenderDrawColor(r, 0, 255, 255, 255);
    SDL_FRect zone1 = { 0,0,WIDTH,ZONE_HEIGHT };
    SDL_RenderFillRect(r, &zone1);

    SDL_SetRenderDrawColor(r, 255, 255, 0, 255);
    SDL_FRect zone2 = { 0,ZONE_HEIGHT,WIDTH,ZONE_HEIGHT };
    SDL_RenderFillRect(r, &zone2);

    SDL_SetRenderDrawColor(r, 255, 0, 255, 255);
    SDL_FRect zone3 = { 0,2*ZONE_HEIGHT,WIDTH,ZONE_HEIGHT };
    SDL_RenderFillRect(r, &zone3);

    SDL_SetRenderDrawColor(r, 255, 255, 255, 0);
    SDL_FRect zone4 = { 0,3*ZONE_HEIGHT,WIDTH,ZONE_HEIGHT };
    SDL_RenderFillRect(r, &zone4);

    SDL_SetRenderDrawColor(r, 255, 255, 0, 0);
    SDL_FRect zone5 = { 0,4*ZONE_HEIGHT,WIDTH,ZONE_HEIGHT };
    SDL_RenderFillRect(r, &zone5);*/
}

void draw_bar(SDL_Renderer* r,struct player *p) {
    SDL_SetRenderDrawColor(r, 0, 0, 0, 1);
    SDL_FRect bar_backround = { 0,0,BAR_WIDTH,BAR_HEIGHT };
    SDL_RenderFillRect(r, &bar_backround);
    
    SDL_SetRenderDrawColor(r, 255, 0, 0, 0.8);
      SDL_FRect bar = { 20,5,0,10 };
    if (p->health > 0) {
      bar = { 10,5,(p->health*(BAR_WIDTH-20))/100,10 };
    }
      
    SDL_RenderFillRect(r, &bar);

}

void draw_menu(SDL_Renderer *r) {
    //Button b(WIDTH/2,HEIGHT/2,200,50);
    //b.draw_button(r);
    


}