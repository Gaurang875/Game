#include "Main.h"
#include <cmath>

BallGame::BallGame(const char *title){
	if(!SDL_Init(SDL_INIT_VIDEO)){
		SDL_Log("Video Initialization failed\n");
		return;
	}
	window = SDL_CreateWindow(
			title, 
			720,
			960,
			SDL_WINDOW_OPENGL
			);
	if(window == NULL){
		SDL_Log("Window Initialization failed\n");
		SDL_Quit();
		return;
	}
	SDL_GetWindowSize(window, &windowWidth, &windowHeight);

	myBucket = new Bucket(windowWidth, windowHeight);
	myBall = new Ball(windowWidth);
	myPowerup = new Powerup(RandomGenerator(), windowHeight, score);

	renderer = SDL_CreateRenderer(window, nullptr);
	if(renderer == NULL){
		SDL_Log("Renderer Initialization failed");
		SDL_DestroyWindow(window);
		SDL_Quit();
		return;
	}
	// for(auto &rect : PowerUps){
	// 	rect = {RandomGenerator(), 50.0f, 25.0f, 25.0f};
	// }
	// power_score = NumberGenerator();
	// SDL_Log("Next powerup generated at: %d\n",power_score);
}

BallGame::~BallGame(){
	Destroy();
	SDL_Quit();
}

void BallGame::Destroy(){
	delete myBucket;
	delete myBall;
	delete myPowerup;
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
}

void BallGame::mainLoop(){
	if(!running){
		return;
	}
	Uint64 fps = 0;
	Uint64 lastTick = 0;
	Uint64 lastFrameTick = SDL_GetTicks();
	while(running){
		Uint64 currentTick = SDL_GetTicks();
		float dt = (currentTick - lastFrameTick)/1000.0f;
		lastFrameTick = currentTick;
		ScreenUpdate(dt);
		fpsCounter(currentTick, fps, lastTick);
	}
}

void BallGame::fpsCounter(Uint64 &ct, Uint64 &fps, Uint64 &lt){
	SDL_Delay(16);
	fps++;
	if(ct > lt + 1000){
		lt = ct;
		auto fps_str="Frame Rate: "+ std::to_string(fps);
		SDL_SetWindowTitle(window, fps_str.c_str());
		fps = 0;
	}
}

void BallGame::ScreenUpdate(float dt){
	Input(dt);
	if(PLAYING){
		SpawnBall(dt);
		myPowerup->powerupGenerator(dt, score, RandomGenerator(),myBucket->bucket);
		SDL_SetRenderDrawColor(renderer, 255, 255, 255, 0);
		Render();
	}
}

void BallGame::Input(float dt){
	while(SDL_PollEvent(&e)){
		if (e.type ==SDL_EVENT_QUIT) running = false;
		else if(e.type == SDL_EVENT_KEY_DOWN){
			if(e.key.key == SDLK_ESCAPE) running = false;
		}
	}
	if(PLAYING){
		myBucket->MoveBucket(dt);
	}
}

void BallGame::SpawnBall(float dt){
	if(!Collided(myBucket->bucket,myBall->ball) && (myBall->ball).y >= windowHeight){
		SDL_Log("Game Over");
		PLAYING = false;
	}
	else{
		if(Collided(myBucket->bucket,myBall->ball)){
			score++;
			myBall->Reset();
			myBall->Position(RandomGenerator());
		}
		if(checkScore()){
			myBall->increaseSpeed();
			myBucket->increaseSpeed();		
		}
		
	}
	myBall->ballMove(dt);

}

// void BallGame::PowerUpGenerator(float dt){
// 	if(allActive()){
// 		countTimer(dt);
// 		return;
// 	}
// 	if(score >= power_score){
// 		int pType = SDL_rand(2);
// 		if(!fall_state[pType]){
// 			fall_state[pType] = true;
// 			PowerUps[pType].x = RandomGenerator();
// 			PowerUps[pType].y = -25;
// 		}
// 		power_score = NumberGenerator();
// 		SDL_Log("Next powerup generated at: %d\n", power_score);
// 	}
// 	FallPowerup(dt);
// }

// void BallGame::renderColor(){
// 	static int red = 255, blue = 255, green = 255, alpha = 255;
// 	static bool called = false;
// 	if(checkScore() && !called){
// 		red = SDL_rand(250);
// 		green = SDL_rand(250);
// 		blue = SDL_rand(250);
// 		called = true;
// 	}
// 	if(!checkScore()) called = false;
// 	SDL_SetRenderDrawColor(renderer, red, green, blue, alpha);
// }

void BallGame::Render(){
	SDL_RenderClear(renderer);
	myBucket->DrawBucket(renderer);    
	myPowerup->drawPowerup(renderer);
	myBall->drawBall(renderer);
	SDL_RenderPresent(renderer);
}

// int BallGame::NumberGenerator(){
// 	int start = 1;
// 	return score + start + SDL_rand(start + 1);
// }

// bool BallGame::allActive(){
// 	for(bool check : power_state){
// 		if(!check) return false;
// 	}
// 	return true;
// }


// void BallGame::countTimer(float dt){
// 	bool canPrint = false;
// 	static float cooldown = 1.0f;
// 	cooldown -= dt;
// 	if(cooldown <= 0){
// 		canPrint = true;
// 		cooldown = 1.0f;
// 	}
// 	else canPrint = false;
//
// 	for(int i=0;i<2;i++){
// 		if(power_state[i] == true){
// 			timer_count[i] -= dt;
// 			if(canPrint){
// 				SDL_Log("time remaining for buff %d is %.2f",i, std::round(timer_count[i]));
// 			}
// 			if(timer_count[i] <= 0){
// 				power_state[i] = false;
// 				RemoveBuff(i);
// 			}
// 		}
// 	}
// }

// void BallGame::ChooseBuff(int powerType){
// 	switch(powerType){
// 		case 0:
// 			GHOST_BALL = true;
// 			SDL_Log("Ghost Ball Active");
// 			PowerUps[0].y = 50;
// 			break;
// 		case 1:
// 			SCORE2X = true;
// 			SDL_Log("2XSCORE Active\n");
// 			PowerUps[1].y = 50;
// 			break;
// 	}
// }
//
// void BallGame::RemoveBuff(int powerType){
// 	switch(powerType){
// 		case 0:
// 			GHOST_BALL = false;
// 			SDL_Log("Ghost ball deactivated\n");
// 			break;
// 		case 1:
// 			SCORE2X = false;
// 			SDL_Log("2XSCORE deactivated\n");
// 			break;
// 	}
// }





bool BallGame::Collided(SDL_FRect bucket, SDL_FRect item){
	return SDL_HasRectIntersectionFloat(&bucket, &item);
}

bool BallGame::checkScore(){
	return score > 0 && (score % 10 == 0); 
}

float BallGame::RandomGenerator(){
	return SDL_rand(windowWidth - 25);
}
