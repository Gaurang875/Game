#ifndef MAIN_H
#define MAIN_H

#include <SDL3/SDL.h>
#include <string>
#include <vector>
#include "Bucket.h"
#include "Ball.h"
#include "Powerup.h"

class BallGame{
	private:
		bool running = true; 			//--|
		void ScreenUpdate(float dt); 		  //--|
		SDL_Window *window; 			    //--|
	SDL_Renderer *renderer; 		      //--|
		int windowWidth, windowHeight; 		        //--|
		bool PLAYING = true; 			          //--|
		bool ALL_ACTIVE = false;		            //--|
		SDL_Event e; 					      //-->BallGame class

		// SDL_FRect ball; 			//-->Ball class
							
		Bucket *myBucket = nullptr;		//-->Bucket class
		Ball *myBall = nullptr;
		
		Powerup *myPowerup = nullptr;
		
		// float ball_speed = 200.0f; 						//-->Ball class
		int score = 0; 								//-->BallGame class

		// void DrawBall(); 							//-->Ball class
	
		void SpawnBall(float dt); 					      //--|
		void fpsCounter(Uint64 &ct, Uint64 &fps, Uint64 &lt); 			//--|
		void Input(float dt); 							  //--|
		void Render(); 								    //--|
		void Destroy(); 							      //--|
		bool Collided(SDL_FRect bucket, SDL_FRect item); 			        //--|
		bool checkScore(); 							          //--|
		void renderColor(); 							            //--|
		float RandomGenerator(); 						              //-->BallGame class

		// void PowerUpGenerator(float dt); 					//--|
		// void DrawPowerUp(); 							  //--|
		// int NumberGenerator();                             			    //--|
		// bool allActive(); 							      //--|
		// void countTimer(float dt); 						        //--|
		// void FallPowerup(float dt);						          //--|
		// void ChooseBuff(int powerType);						            //--|
		// void RemoveBuff(int powerType);						              //-->>Powerup class

	public:
		BallGame(const char *title); //--|
		~BallGame(); 			//--|	
		void mainLoop(); 		  //--> BallGame class
};

#endif
