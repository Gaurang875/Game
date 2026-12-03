#include "Powerup.h"

Powerup::Powerup(float randomPos, int windowHeight, int score){
	extra_life = {
		randomPos,
		50.0f,
		25.0f,
		25.0f
	};
	for (auto &rect : PowerUps) rect  = {20.0f, 50.0f, 25.0f, 25.0f};
	this->windowHeight = windowHeight;
	power_score  = numberGenerator(score);
	SDL_Log("Next powerup generated at: %d\n",power_score);
}

int Powerup::numberGenerator(int score){
	int start = 1;
	return score + start + SDL_rand(start + 1);
}

void Powerup::powerupGenerator(float dt, int score, int random, SDL_FRect bucket){
	if(allActive()){
		countTimer(dt);
		return;
	}
	if(score >= power_score){
		int pType = SDL_rand(2);
		if(!fall_state[pType]){
			fall_state[pType] = true;
			PowerUps[pType].x = random;
			PowerUps[pType].y = -25;
		}
		power_score = numberGenerator(score);
	}
	fallPowerup(dt, bucket);
}

void Powerup::drawPowerup(SDL_Renderer *renderer){

	for(int i=0; i<2; i++){
		if(fall_state[i]){
			if(i == 0){
				SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
			}
			if(i == 1){
				SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
			}
			SDL_RenderFillRect(renderer, &PowerUps[i]);
		}
	}
}

void Powerup::chooseBuff(int powerType){
	switch(powerType){
		case 0:
			GHOST_BALL = true;
			SDL_Log("Ghost Ball activated\n");
			PowerUps[0].y = 50;
			break;
		case 1:
			SCORE2X = true;
			SDL_Log("2X Score activated\n");
			PowerUps[1].y = 50;
			break;
	}
}

void Powerup::removeBuff(int powerType){
	switch(powerType){
		case 0:
			GHOST_BALL = false;
			SDL_Log("Ghost Ball de-activated\n");
			break;
		case 1:
			SCORE2X = false;
			SDL_Log("2X Score de-activated\n");
			break;
	}

}

bool Powerup::allActive(){
	for(bool check : power_state){
		if(!check) return false;
	}
	return true;

}

void Powerup::fallPowerup(float dt, SDL_FRect bucket){
	float steps = powerfall_speed * dt;
	for(int i=0;i<2;i++){
		if(fall_state[i]){
			PowerUps[i].y += steps;
			if(Collision(bucket, PowerUps[i])){
				power_state[i] = true;
				fall_state[i] = false;
				timer_count[i] = 10.0f;
				chooseBuff(i);
			}        
			else if(PowerUps[i].y > windowHeight){
				fall_state[i] = false;
			}
		}
		else continue;
	}
	countTimer(dt);
}

void Powerup::countTimer(float dt){
	bool canPrint = false;
	static float cooldown = 1.0f;
	cooldown -= dt;
	if(cooldown <= 0){
		canPrint = true;
		cooldown = 1.0f;
	}
	else canPrint = false;

	for(int i=0;i<2;i++){
		if(power_state[i] == true){
			timer_count[i] -= dt;
			if(canPrint){
				SDL_Log("time remaining for buff %d is %.2f",i, timer_count[i]);
			}
			if(timer_count[i] <= 0){
				power_state[i] = false;
				removeBuff(i);
			}
		}
	}

}

bool Powerup::Collision(SDL_FRect bucket, SDL_FRect powerup){
	return SDL_HasRectIntersectionFloat(&bucket, &powerup);

}
