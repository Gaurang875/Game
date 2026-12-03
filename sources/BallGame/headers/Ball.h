#ifndef BALL_H
#define BALL_H
#include<SDL3/SDL.h>

class Ball{
	private:
		float ball_speed = 200.0f;
	public:
		SDL_FRect ball;
		void ballMove(float dt);
		void Reset();
		void drawBall(SDL_Renderer *renderer);
		void increaseSpeed();
		void Position(float value);
		Ball(int windowWidth);
};

#endif
