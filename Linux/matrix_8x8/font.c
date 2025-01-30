#include "font.h"
/* Digital                            0     1     2     3     4     5     6     7  */
const unsigned char simvol_0[8] = {0x0e, 0x11, 0x13, 0x15, 0x19, 0x11, 0x0e, 0x00};
const unsigned char simvol_1[8] = {0x04, 0x0c, 0x04, 0x04, 0x04, 0x04, 0x0e, 0x00};
const unsigned char simvol_2[8] = {0x0e, 0x11, 0x01, 0x02, 0x04, 0x08, 0x1f, 0x00};
const unsigned char simvol_3[8] = {0x1f, 0x02, 0x04, 0x02, 0x01, 0x11, 0x0e, 0x00};
const unsigned char simvol_4[8] = {0x02, 0x06, 0x0a, 0x12, 0x1f, 0x02, 0x02, 0x00};
const unsigned char simvol_5[8] = {0x1f, 0x10, 0x1e, 0x01, 0x01, 0x11, 0x0e, 0x00};
const unsigned char simvol_6[8] = {0x06, 0x08, 0x10, 0x1e, 0x11, 0x11, 0x0e, 0x00};
const unsigned char simvol_7[8] = {0x1f, 0x01, 0x02, 0x04, 0x08, 0x08, 0x08, 0x00};
const unsigned char simvol_8[8] = {0x0e, 0x11, 0x11, 0x0e, 0x11, 0x11, 0x0e, 0x00};
const unsigned char simvol_9[8] = {0x0e, 0x11, 0x11, 0x0f, 0x01, 0x02, 0x0c, 0x00};
const unsigned char simvol_d_dot[8] = {0x00, 0x0c, 0x0c, 0x00, 0x0c, 0x0c, 0x00, 0x00};
const unsigned char simvol_space[8] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
const unsigned char simvol_dot[8] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x18, 0x00};
const unsigned char simvol_dash[8] = {0x00, 0x00, 0x00, 0x1f, 0x00, 0x00, 0x00, 0x00 };

/* Big char */
const unsigned char simvol_A[8] = {0b00000100, 0b00001010, 0b00010001, 0b00010001, 0b00011111, 0b00010001, 0b00010001, 0b00000000};
const unsigned char simvol_B[8] = {0b00011110, 0b00010001, 0b00010001, 0b00011110, 0b00010001, 0b00010001, 0b00011110, 0b00000000};
const unsigned char simvol_C[8] = {0b00001110, 0b00010001, 0b00010000, 0b00010000, 0b00010000, 0b00010001, 0b00001110, 0b00000000};
const unsigned char simvol_D[8] = {0b00011110, 0b00010001, 0b00010001, 0b00010001, 0b00010001, 0b00010001, 0b00011110, 0b00000000};
const unsigned char simvol_E[8] = {0b00011111, 0b00010000, 0b00010000, 0b00011110, 0b00010000, 0b00010000, 0b00011111, 0b00000000};
const unsigned char simvol_F[8] = {0b00011111, 0b00010000, 0b00010000, 0b00011110, 0b00010000, 0b00010000, 0b00010000, 0b00000000};
const unsigned char simvol_G[8] = {0b00001110, 0b00010001, 0b00010000, 0b00010000, 0b00010011, 0b00010001, 0b00001110, 0b00000000};
const unsigned char simvol_H[8] = {0b00010001, 0b00010001, 0b00010001, 0b00011111, 0b00010001, 0b00010001, 0b00010001, 0b00000000};
const unsigned char simvol_I[8] = {0b00011111, 0b00000100, 0b00000100, 0b00000100, 0b00000100, 0b00000100, 0b00011111, 0b00000000};
const unsigned char simvol_J[8] = {0b00001111, 0b00000001, 0b00000001, 0b00000001, 0b00000001, 0b00001001, 0b00000110, 0b00000000};
const unsigned char simvol_K[8] = {0b00010001, 0b00010010, 0b00010100, 0b00011000, 0b00010100, 0b00010010, 0b00010001, 0b00000000};
const unsigned char simvol_L[8] = {0b00010000, 0b00010000, 0b00010000, 0b00010000, 0b00010000, 0b00010000, 0b00011111, 0b00000000};
const unsigned char simvol_M[8] = {0b00010001, 0b00011011, 0b00010101, 0b00010001, 0b00010001, 0b00010001, 0b00010001, 0b00000000};
const unsigned char simvol_N[8] = {0b00010001, 0b00010001, 0b00011001, 0b00010101, 0b00010011, 0b00010001, 0b00010001, 0b00000000};
const unsigned char simvol_O[8] = {0b00001110, 0b00010001, 0b00010001, 0b00010001, 0b00010001, 0b00010001, 0b00001110, 0b00000000};
const unsigned char simvol_P[8] = {0b00011110, 0b00010001, 0b00010001, 0b00011110, 0b00010000, 0b00010000, 0b00010000, 0b00000000};
const unsigned char simvol_R[8] = {0b00011110, 0b00010001, 0b00010001, 0b00011110, 0b00010100, 0b00010010, 0b00010001, 0b00000000};
const unsigned char simvol_S[8] = {0b00001110, 0b00010001, 0b00010000, 0b00001110, 0b00000001, 0b00010001, 0b00001110, 0b00000000};
const unsigned char simvol_T[8] = {0b00011111, 0b00000100, 0b00000100, 0b00000100, 0b00000100, 0b00000100, 0b00000100, 0b00000000};
const unsigned char simvol_U[8] = {0b00010001, 0b00010001, 0b00010001, 0b00010001, 0b00010001, 0b00010001, 0b00001110, 0b00000000};
const unsigned char simvol_V[8] = {0b00010001, 0b00010001, 0b00010001, 0b00010001, 0b00010001, 0b00001010, 0b00000100, 0b00000000};
const unsigned char simvol_W[8] = {0b00010001, 0b00010001, 0b00010001, 0b00010101, 0b00010101, 0b00010101, 0b00001111, 0b00000000};
const unsigned char simvol_Y[8] = {0b00010001, 0b00010001, 0b00001010, 0b00000100, 0b00000100, 0b00000100, 0b00000100, 0b00000000};
const unsigned char simvol_Z[8] = {0b00011111, 0b00000001, 0b00000010, 0b00000100, 0b00001000, 0b00010000, 0b00011111, 0b00000000};

/* Small char */
const unsigned char simvol_a[8] = {0b00000000, 0b00000000, 0b00001110, 0b00000001, 0b00001111, 0b00010001, 0b00001111, 0b00000000};
const unsigned char simvol_b[8] = {0b00010000, 0b00010000, 0b00010000, 0b00010110, 0b00011001, 0b00010001, 0b00011110, 0b00000000};
const unsigned char simvol_c[8] = {0b00000000, 0b00000000, 0b00000000, 0b00001110, 0b00010000, 0b00010001, 0b00001110, 0b00000000};
const unsigned char simvol_d[8] = {0b00000001, 0b00000001, 0b00000001, 0b00001101, 0b00010011, 0b00010001, 0b00001111, 0b00000000};
const unsigned char simvol_e[8] = {0b00000000, 0b00000000, 0b00001110, 0b00010001, 0b00011111, 0b00010000, 0b00001110, 0b00000000};
const unsigned char simvol_f[8] = {0b00000110, 0b00001001, 0b00001000, 0b00011100, 0b00001000, 0b00001000, 0b00001000, 0b00000000};
const unsigned char simvol_g[8] = {0b00000000, 0b00000000, 0b00001111, 0b00010001, 0b00001111, 0b00000001, 0b00001110, 0b00000000};
const unsigned char simvol_h[8] = {0b00010000, 0b00010000, 0b00010110, 0b00011001, 0b00010001, 0b00010001, 0b00010001, 0b00000000};
const unsigned char simvol_i[8] = {};
const unsigned char simvol_j[8] = {};
const unsigned char simvol_k[8] = {};
const unsigned char simvol_l[8] = {};
const unsigned char simvol_m[8] = {};
const unsigned char simvol_n[8] = {};
const unsigned char simvol_o[8] = {};
const unsigned char simvol_p[8] = {};
const unsigned char simvol_r[8] = {};
const unsigned char simvol_s[8] = {};
const unsigned char simvol_t[8] = {};
const unsigned char simvol_u[8] = {};
const unsigned char simvol_v[8] = {};
const unsigned char simvol_w[8] = {};
const unsigned char simvol_y[8] = {};
const unsigned char simvol_z[8] = {};

// 0b00000000
// 0b00000000
// 0b00000000
// 0b00000000
// 0b00000000
// 0b00000000
// 0b00000000
// 0b00000000


// 