#ifndef MATRIX_F
#define MATRIX_F
#define PI 3.14159
#define CANNOT_MULTIPLY_MATRIX 1
#define INVALID_MATRIX 2
#define RAD_TO_ANGLE(n) ((n) * 180.0 / PI)
#define ANGLE_TO_RAD(n) ((n) * PI / 180.0)


typedef struct { // max matrix dimentions is 4x4
    int row;
    int col;
    float matrix[16];
} MATRIX;

int check_error(int x){
    if (CANNOT_MULTIPLY_MATRIX & x) printf("ERROR: Cannot multiply matricies.\n");
    if (INVALID_MATRIX & x) printf("ERROR: Given matrix was invalid for operation.\n");
}

void print_matrix_raw(MATRIX m){
    for (int i = 0; i < 16; i++){
        printf("%f\n" ,m.matrix[i]);
    }
}

void print_matrix_auto(MATRIX m){
    for (int i = 0; i < m.col *m.row; i++){
        printf("%f\n" ,m.matrix[i]);
    }
}

void print_matrix(MATRIX m, int row, int col){
    if (col <= 0 || row <= 0 || col > m.col || row > m.row) return;
    for (int r = 0; r < row; r++){
        for (int c = 0; c < col; c++){
            printf("%0.1f  ", m.matrix[(r*m.col) + c]); 
        }
        printf("\n");
    }
}

static inline float row_times_colume(const MATRIX *m1, const MATRIX *m2, int current_row, int current_col){ 
    float total = 0;
    for (int i = 0; i < m1->col; i++){
        total += m1->matrix[i + m1->col*(current_row)] * m2->matrix[i*m2->col + (current_col)];
    }
    return total;
}
/* 1. so far iv stumbled upon a few small bugs and logic errors while programming these matrix functions, but one worth mentioning is once i finished
and wanted to test them , i kept getting segmentation faults and originally though that it must be a out of boundry mistake, (there was) but that
wasnt the main issue, as i was thinking , i realised that i hadnt initialised row and col inside the result matrix, which caused undefined behavior
and must have put a random junk number (probably negative or too big or NAN since its a float)*/


static inline float *get_matrix_element_adr(MATRIX *m, int row, int col){
    if (col < 0 || row < 0 || col >= m->col || row >= m->row) return NULL;
    return &m->matrix[row*m->col + col];
}

int matrix_product(const MATRIX *m1, const MATRIX *m2, MATRIX * restrict r){
    //printf("m1: %dx%d, m2: %dx%d\n", m1->row, m1->col, m2->row, m2->col);
    if (m1->col != m2->row) return CANNOT_MULTIPLY_MATRIX;
    //printf("g\n");
    r->row = m1->row;
    r->col = m2->col;
    for (int current_row = 0; current_row < m1->row; current_row++){
        for (int current_col = 0; current_col < m2->col; current_col++){
            //printf("%i\n", current_row);
            float *element = get_matrix_element_adr(r ,current_row, current_col);
            if (element == NULL) return INVALID_MATRIX;
            *element = row_times_colume(m1, m2, current_row, current_col);
        }
    }
    return 0;
}

int create_rotation_x(MATRIX *x, float angle){
    if (x == NULL) return INVALID_MATRIX;
    angle = ANGLE_TO_RAD(angle);
    x->row = 4;
    x->col = 4;
    memset(x->matrix, 0, sizeof(x->matrix));

    x->matrix[0] = 1;
    x->matrix[5] = cosf(angle); x->matrix[6] = -sinf(angle);
    x->matrix[9] = sinf(angle); x->matrix[10] = cosf(angle);
    x->matrix[15] = 1;

    return 0;
}

int create_rotation_y(MATRIX *y, float angle){
    if (y == NULL) return INVALID_MATRIX;
    angle = ANGLE_TO_RAD(angle);
    y->row = 4;
    y->col = 4;
    memset(y->matrix, 0, sizeof(y->matrix));

    y->matrix[0] = cosf(angle);
    y->matrix[2] = sinf(angle); y->matrix[5] = 1;
    y->matrix[8] = -sinf(angle); y->matrix[10] = cosf(angle);
    y->matrix[15] = 1;

    return 0;
}

int create_rotation_z(MATRIX *z, float angle){
    if (z == NULL) return INVALID_MATRIX;
    angle = ANGLE_TO_RAD(angle);
    z->row = 4;
    z->col = 4;
    memset(z->matrix, 0, sizeof(z->matrix));

    z->matrix[0] = cosf(angle);
    z->matrix[1] = -sinf(angle); z->matrix[4] = sinf(angle);
    z->matrix[5] = cosf(angle); z->matrix[10] = 1;
    z->matrix[15] = 1;

    return 0;
}


void clamp(float *x, float min, float max){

    if (!x) return;

    *x = (*x <= min) ? min : *x;
    *x = (*x >= max) ? max : *x;
}

void oscil(float *x, float k, float max, float min){ // random ahh function 
    static int vib = 1;
    if (vib) *x += k; else *x -= k;
    
    vib = (*x < max) ? 1 : 0;
    vib = (*x < min) ? 0 : 1;
}


/*void rainbow(float *restrict r, float *restrict g, float *restrict b, float k){
    static float current_phase = 0;
    oscil(&current_phase, 0.01, PI, 0);
    *g = sin(-current_phase);
    *b = sin(current_phase);
    

}*/
#endif 
