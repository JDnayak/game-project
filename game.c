#include<ncurses.h>
#include<unistd.h>

int main(){
	float x1_strike = 3.0f, y1_strike = 15.0f;
	float x2_strike = 30.0f, y2_strike = 15.0f;
	float x = 15.0f, y = 15.0f;
	float dx = 0.25f,dy = 0.25f;
	int ch;
	int top_boundary = 5;
	int bottom_boundary = 25;

	initscr();
	noecho();
	curs_set(0);
	keypad(stdscr, TRUE);
	nodelay(stdscr, TRUE);

	int running = 1;

	while(running){
		ch = getch();
		switch(ch){
			case KEY_UP:
				y1_strike -= 1.25f;
				break;
			case KEY_DOWN:
				y1_strike += 1.25f;
				break;
			case 'i':
				y2_strike -= 1.25f;
				break;
			case 'k':
				y2_strike += 1.25f;
				break;
			case ' ':
				dx = 0;
				dy = 0;
				break;
			case 'r':
				dx = 0.25f;
				dy = 0.25f;
				break;

			case 'q':
				running = 0;
			 	break;
		}
		
		x += dx;
		y += dy;
			
		if(y1_strike <= 5) y1_strike = 5;
		if(y1_strike >= 25) y1_strike = 25;
		if(y2_strike <= 5) y2_strike = 5;
		if(y2_strike >= 25) y2_strike = 25;

		if((int)x < 0) running = 0;
		if((int)x >= 32) running = 0;
		if(y < 5 && dy < 0){
       			dy = -dy;
		}
		if(y > 25 && dy > 0) {
			dy = -dy;
		}
				
		if(x <= x1_strike && y < y1_strike + 1.0f && y > y1_strike - 1.0f && dx < 0) {
			dx = -dx;		
		}
		if(x >=x2_strike && y < y2_strike + 0.25f && y > y2_strike - 0.25f) {
			dx = -dx;			
		}

		clear();

		mvhline(top_boundary,0,'-',32);
		mvhline(bottom_boundary,0,'-',32);
		mvprintw((int)y1_strike, (int)x1_strike, "|");
		mvprintw((int)y2_strike, (int)x2_strike, "|");
		mvprintw((int)y,(int)x, "o");
		mvprintw(0, 0, "Use arrow to move, q to quit");
		refresh();

		usleep(16000);
	}
	endwin();
	return 0;
}

