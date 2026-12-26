// math3d.h: the vectors and matrices of the 3D library, and what math3d.cpp has for them. The names are
// ours. How many names it declares matters: VC 5.0 orders the operands of float + and * partly by the
// number a name gets (docs/research/discoveries.md, session 33).
struct Vec {
    float x, y, z;
};
struct Mat {
    float m[4][4];
};
int is_power_of_2(int n);
int lowest_bit(int n);
Mat identity_matrix();
Mat zero_matrix();
void init_angle_tables(int n);
int direction_to(float x1, float y1, float x2, float y2);
void sort_3_pairs(float *a, float *ka, float *b, float *kb, float *c, float *kc);
void swap_pairs(float *a, float *b, float *c, float *d);
Vec *vec_normalize(Vec *v);
void vec_set(Vec *v, float x, float y, float z);
void vec_copy(Vec *to, const Vec *from);
int vec_is(const Vec *v, float x, float y, float z);
void vec_normalize2(Vec *v);
int vec_equal(const Vec *a, const Vec *b);
void vec_scale_by(Vec *v, float s);
void vec_scale(Vec *to, float s, const Vec *from);
void vec_negate(Vec *v);
void vec_negated(Vec *to, const Vec *from);
void mat_copy(Mat *to, const Mat *from);
void mat_rotate_x(float *to, int angle, const float *m);
void mat_transpose3(float *m);
void mat_rotate_y(float *to, int angle, const float *m);
void mat_multiply3(float *to, const float *a, const float *b);
void transform_point(Vec *to, const Vec *v, const Mat *m);
void transform_vector(Vec *to, const Vec *v, const Mat *m);
void mat_position(Vec *to, int unused, const float *m);
void vec_cross(Vec *to, const Vec *a, const Vec *b);
void vec_dot(float *to, const Vec *a, const Vec *b);
void vec_length(float *to, const Vec *v);
void vec_add(Vec *to, const Vec *a, const Vec *b);
void vec_subtract(Vec *to, const Vec *a, const Vec *b);
float *mat_transpose(float *to, const float *m);
void mat_look_along(float *m, const float *direction, const float *up);
float *mat_from_rows(float *to, const float *z, const float *y, const float *x);
// matrix3d.cpp
Mat inverse(const Mat &);
Mat transpose(const Mat &);
Mat multiply(const Mat &, const Mat &);
Mat rotate_x(float);
Mat rotate_y(float);
