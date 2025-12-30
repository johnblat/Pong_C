#include "./raylib/include/raylib.h"
#include "./raylib/include/raymath.h"
#include <math.h>
#include <stdio.h>
#include <stdint.h>

float paddle_padding;
int32_t screen_size;
float screen_size_f;
Rectangle p1_paddle;
Rectangle p2_paddle;
float p1_speed;
float p2_speed;
int32_t p1_score;
int32_t p2_score;
float fast_speed = 20;
float slow_speed = 10;
Rectangle ball;
Vector2 ball_direction;
float ball_speed;


typedef enum Tag_App_State {
	AS_Main_Menu,
	AS_Game,
} App_State;

App_State app_state;


void app_state_main_menu_update_and_render() {
	if(IsKeyPressed(KEY_ENTER)) {
		app_state = AS_Game;
		return;
	}

	BeginDrawing();
	ClearBackground(GRAY);
	DrawText("PONG", 20, 0, 120, BLACK);
	DrawText("Press Start to Play", 20, 200, 50, BLACK);
	EndDrawing();
}


void app_state_game_update_and_render() {
	{ // move paddles
		KeyboardKey p1_up_button = KEY_W;
		KeyboardKey p1_down_button = KEY_S;

		KeyboardKey p2_up_button = KEY_UP;
		KeyboardKey p2_down_button = KEY_DOWN;

		if(IsKeyDown(KEY_SPACE)) {
			p1_speed = slow_speed;
		} else {
			p1_speed = fast_speed;
		}

		if(IsKeyDown(KEY_RIGHT_SHIFT)) {
			p2_speed = slow_speed;
		} else {
			p2_speed = fast_speed;
		}

		if(IsKeyDown(p1_up_button)) {
			p1_paddle.y -= p1_speed;
		}
		if(IsKeyDown(p1_down_button)) {
			p1_paddle.y += p1_speed;
		}

		if(IsKeyDown(p2_up_button)) {
			p2_paddle.y -= p2_speed;
		}
		if(IsKeyDown(p2_down_button)) {
			p2_paddle.y += p2_speed;
		}
	}

	float screen_top_y = 0;
	float screen_bottom_y = screen_size_f;

	{ // stop paddles from exiting the screen
		float p1_paddle_top_y = p1_paddle.y;
		float p1_paddle_bottom_y = p1_paddle.y + p1_paddle.height;

		float p2_paddle_top_y = p2_paddle.y;
		float p2_paddle_bottom_y = p2_paddle.y + p2_paddle.height;

		

		if(p1_paddle_top_y < screen_top_y) {
			p1_paddle.y = screen_top_y;
		}
		if(p2_paddle_top_y < screen_top_y) {
			p2_paddle.y = screen_top_y;
		}

		if(p1_paddle_bottom_y > screen_bottom_y) {
			p1_paddle.y = screen_bottom_y - p1_paddle.height;
		}

		if(p2_paddle_bottom_y > screen_bottom_y) {
			p2_paddle.y = screen_bottom_y - p2_paddle.height;
		}
	}

	{ // move ball
		ball_direction = Vector2Normalize(ball_direction);

		Vector2 ball_velocity = Vector2Scale(ball_direction, ball_speed);

		ball.x += ball_velocity.x;
		ball.y += ball_velocity.y;

		if(ball.x + ball.width > screen_size_f) {
			ball.x = screen_size_f/2 - ball.width/2;
			ball.y = screen_size_f/2 - ball.height/2;
			ball_direction.y = 0;
			p1_score += 1;
		}
		if(ball.x < 0) {
			ball.x = screen_size_f/2 - ball.width/2;
			ball.y = screen_size_f/2 - ball.height/2;
			ball_direction.y = 0;
			p2_score += 1;
		}

		float ball_top_y = ball.y;
		float ball_bottom_y = ball.y + ball.height;

		if (ball_top_y < screen_top_y) {
			ball.y = 0;
			ball_direction.y = -ball_direction.y;
		}
		if (ball_bottom_y > screen_bottom_y) {
			ball.y = screen_bottom_y - ball.height;
			ball_direction.y = -ball_direction.y;
		}

		if (CheckCollisionRecs(p1_paddle, ball)) {
			Rectangle collision_rectangle = GetCollisionRec(p1_paddle, ball);
			float collision_rectangle_mid_y =  collision_rectangle.y  + collision_rectangle.height/2;
			float relative_intersect_y = p1_paddle.y+(p1_paddle.height/2) - collision_rectangle_mid_y;
			float normalized_intersect_y = relative_intersect_y/(p1_paddle.height/2);
			float bounce_angle = normalized_intersect_y * (5*3.14/12); // 75 degrees
			ball_direction.x = cosf(bounce_angle);
			ball_direction.y = -sinf(bounce_angle);
		}
		if (CheckCollisionRecs(p2_paddle, ball)) {

			Rectangle collision_rectangle = GetCollisionRec(p2_paddle, ball);
			float collision_rectangle_mid_y = collision_rectangle.y + collision_rectangle.height/2;
			float relative_intersect_y = p2_paddle.y+(p2_paddle.height/2) - collision_rectangle_mid_y;
			float normalized_intersect_y = relative_intersect_y/(p2_paddle.height/2);
			float bounce_angle = normalized_intersect_y * (5*3.14/12); // 75 degrees
			ball_direction.x = -cosf(bounce_angle);
			ball_direction.y = -sinf(bounce_angle);

		}

	}

	BeginDrawing();
	ClearBackground(GRAY);

	{ // draw paddles
		DrawRectangleRec(p1_paddle, WHITE);
		DrawRectangleRec(p2_paddle, WHITE); 
	}

	{ // draw midline
		float screen_mid_x = screen_size_f/2;
		Vector2 start_pt = {screen_mid_x, 0};
		Vector2 end_pt = {screen_mid_x, screen_size_f};

		DrawLineEx(start_pt, end_pt, 10, LIGHTGRAY);
	}

	{ /// draw score
		int32_t p1_score_x = screen_size/4;
		int32_t p2_score_x = screen_size/2 + screen_size/4;
		int32_t score_y = screen_size/2;

		char p1_score_text[3];
		char p2_score_text[3];

		snprintf(p1_score_text, sizeof(p1_score_text), "%d", p1_score);
		snprintf(p2_score_text, sizeof(p2_score_text), "%d", p2_score);

		DrawText(p1_score_text, p1_score_x, score_y, 72, DARKGRAY);
		DrawText(p2_score_text, p2_score_x, score_y, 72, DARKGRAY);

	}

	{ // draw ball
		DrawRectangleRec(ball, WHITE);
	}

	EndDrawing();
	
}

int main() {

	app_state = AS_Main_Menu;

	paddle_padding = 10;
	screen_size = 720;
	screen_size_f = (float) screen_size;
	float paddle_width = 20;
	float paddle_height = 100;

	p1_paddle = (Rectangle){
		paddle_padding, 
		screen_size_f/2 - paddle_height/2, 
		paddle_width, 
		paddle_height
	};

	p2_paddle = (Rectangle){
		screen_size_f-paddle_padding-paddle_width, 
		screen_size_f/2 - paddle_height/2, 
		paddle_width, 
		paddle_height
	};

	const float ball_size = 20;
	ball = (Rectangle) {
		screen_size_f/2 - ball_size/2, 
		screen_size_f/2 - paddle_height/2, 
		ball_size, 
		ball_size
	};

	p1_score = 0;
	p2_score = 0;

	fast_speed = 20;
	slow_speed = 10;

	p1_speed = 20;
	p2_speed = 20;

	ball_direction = (Vector2){0.5, 1};
	ball_speed = 10;

	InitWindow(720, 720, "Pong");
	SetTargetFPS(60);

	while(!WindowShouldClose())	{
		switch (app_state) {
		case AS_Main_Menu:
			app_state_main_menu_update_and_render();
			break;
		case AS_Game:
			app_state_game_update_and_render();
			break;
		}


	}

	return 0;
}