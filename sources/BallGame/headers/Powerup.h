#ifndef POWERUP_H
#define POWERUP_H


#include<vector>
#include<SDL3/SDL.h>

class Powerup{
	private:
		int windowHeight;
		SDL_FRect extra_life;						      
		int power_score = 0; 						      
		float powerfall_speed = 200.0f; 				      
		bool GHOST_BALL = false; 					      
		bool SCORE2X = false; 
		int extra_life_score = 150;

		std::vector<SDL_FRect>PowerUps = std::vector<SDL_FRect>(3);	      
			      
		float timer_count[3] = {5.0f, 5.0f, 5.0f}; 			      
		bool fall_state[3] = {false, false, false};

		int numberGenerator(int score);
		
	public:
		void powerupGenerator(float dt, int score, int random, SDL_FRect bucket);//done
		bool power_state[3] = {false, false, false}; 
		void drawPowerup(SDL_Renderer *renderer); //done
		void chooseBuff(int powerType); //done
		void removeBuff(int powerType);  //done
		bool allActive();  //done
		void countTimer(float dt);  //done
		Powerup(float randomPos, int windowHeight, int score);
		bool Collision(SDL_FRect bucket, SDL_FRect powerup);
		void fallPowerup(float dt, SDL_FRect bucket);

};

#endif
