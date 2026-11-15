#include "Ball.h"

Ball::Ball(int windowWidth){
	ball = {
		(float)SDL_rand(windowWidth - 25),
		-25.0f,
		25.0f,
		25.0f
	};
}

void Ball::ballMove(float dt){
	ball.y += ball_speed * dt;
}

void Ball::Reset(){
	ball.y = -25.0f;
}

void Ball::drawBall(SDL_Renderer *renderer){
	SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
	SDL_RenderFillRect(renderer, &ball); 
}

void Ball::increaseSpeed(){
	ball_speed += 50.0f;
}

void Ball::Position(float value){
	ball.x = value;
}
