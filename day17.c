#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int step(int *x, int *y, int *vx, int *vy)
{
    *x += *vx;
    *y += *vy;
    *vx = (*vx - 1) * (*vx > 0) + (*vx + 1) * (*vx < 0);
    *vy -= 1;
    return 0;
}

float quad_right(int a, int b, int c){
    float x_plus = (-b + sqrt(b ^ 2 - 4 * a * c)) / 2 / a;
    return x_plus;
}

float quad_left(int a, int b, int c){
    float x_minus = (-b - sqrt(b ^ 2 - 4 * a * c)) / 2 / a;
    return x_minus;
}

float quadratic_pos(int a, int b, int c)
{
    float x_plus = quad_right(a, b, c);
    float x_minus = quad_right(a, b, c);
    return x_plus * (x_plus >= 0) + x_minus * (x_plus < 0);
}

int min(int a, int b)
{
    return a * (a <= b) + b * (a > b);
}

int max(int a, int b)
{
    return a * (a >= b) + b * (a < b);
}

int day17a(char *filename)
{
    int x1, x2, y1, y2;
    FILE *file;

    file = fopen(filename, "r");

    if (file) {
        fscanf(file, "target area: x=%d..%d, y=%d..%d", &x1, &x2, &y1, &y2);

        // part a
        int vy_max = abs(min(y1, y2)) - 1;
        printf("max height %d\n", vy_max * (vy_max + 1) / 2);

        // part b
        // doesn't necessarily have to stop
        int vy_min = min(y1, y2);  // in one step, gets fired down and just clips the bottom
        // at least i have a search range now
        printf("vy = %d — %d\n", vy_min, vy_max);
        // int min_vx_rest = (int)ceil(quadratic_pos(1, 1, -2 * x1));
        // int max_vx_rest = (int)floor(quadratic_pos(1, 1, -2 * x2));
        // printf("%d, %d\n", min_vx_rest, max_vx_rest);

        // x can be computed using sum of integers running backwards in time from its end point
        // oh well end point is then just sum — ah now i recognise the part a formula!
        // work out time when
        // in the example vx|vy and vy|vx are both cts, but idk if that's true in general
        // min vx to search is when it just stops on the left
        // max vx is when it 
        int day17b = 0;
        for (int vy = vy_min; vy <= vy_max; vy++) {
            printf("%d\n", vy);
            int t2 = (int)floor(quad_right(1, 2*vy+1, 2*min(y1, y2)));
            int t1 = (int)ceil(quad_left(1, 2*vy+1, 2*min(y1, y2)));
            if (t1 < 0) {
                t1 = (int)floor(quad_right(1, 2*vy+1, 2*max(y1, y2)));
            }
            printf("t1=%d, t2=%d\n", t1, t2);
            int vx_max = max(x1, x2);
            int vx = vx_max;
            while (vx*(vx+1)/2 >= min(x1, x2)) {
                // run trajectory until either intersection or below bottom and going down
                int x = 0;
                int y = 0;
                int vxt = vx;
                int vyt = vy;
                while ((x <= x2) && !((y<y1)&&(vyt<0))) {
                    step(&x, &y, &vxt, &vyt);
                    if ((x>=x1)&&(x<=x2)&&(y>=y1)&&(y<=y2)) {
                        day17b++;
                        break;
                    }
                }
                vx--;
            }
        }
        printf("day 17b: %d\n", day17b);
        // or just think about extreme cases. max vx where it reaches far side in one
        // step, i.e. vx_max = max(x1, x2)
        // Minimum when it stops on the left, so sum of ints from 1 to vx_min
        // = min(x1, x2)
    } else {
        perror(filename);
        return 1;
    }

    fclose(file);
    return 0;
}

int main(int argc, char **argv)
{
    day17a(argv[1]);
    return 0;
}
