#include "pose.h"

namespace {
#define DIM 18
#define EDIM 18
#define MEDIM 18
typedef void (*Hfun)(double *, double *, double *);
const static double MAHA_THRESH_4 = 7.814727903251177;
const static double MAHA_THRESH_10 = 7.814727903251177;
const static double MAHA_THRESH_13 = 7.814727903251177;
const static double MAHA_THRESH_14 = 7.814727903251177;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_7087824784600656342) {
   out_7087824784600656342[0] = delta_x[0] + nom_x[0];
   out_7087824784600656342[1] = delta_x[1] + nom_x[1];
   out_7087824784600656342[2] = delta_x[2] + nom_x[2];
   out_7087824784600656342[3] = delta_x[3] + nom_x[3];
   out_7087824784600656342[4] = delta_x[4] + nom_x[4];
   out_7087824784600656342[5] = delta_x[5] + nom_x[5];
   out_7087824784600656342[6] = delta_x[6] + nom_x[6];
   out_7087824784600656342[7] = delta_x[7] + nom_x[7];
   out_7087824784600656342[8] = delta_x[8] + nom_x[8];
   out_7087824784600656342[9] = delta_x[9] + nom_x[9];
   out_7087824784600656342[10] = delta_x[10] + nom_x[10];
   out_7087824784600656342[11] = delta_x[11] + nom_x[11];
   out_7087824784600656342[12] = delta_x[12] + nom_x[12];
   out_7087824784600656342[13] = delta_x[13] + nom_x[13];
   out_7087824784600656342[14] = delta_x[14] + nom_x[14];
   out_7087824784600656342[15] = delta_x[15] + nom_x[15];
   out_7087824784600656342[16] = delta_x[16] + nom_x[16];
   out_7087824784600656342[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_2804614215594747713) {
   out_2804614215594747713[0] = -nom_x[0] + true_x[0];
   out_2804614215594747713[1] = -nom_x[1] + true_x[1];
   out_2804614215594747713[2] = -nom_x[2] + true_x[2];
   out_2804614215594747713[3] = -nom_x[3] + true_x[3];
   out_2804614215594747713[4] = -nom_x[4] + true_x[4];
   out_2804614215594747713[5] = -nom_x[5] + true_x[5];
   out_2804614215594747713[6] = -nom_x[6] + true_x[6];
   out_2804614215594747713[7] = -nom_x[7] + true_x[7];
   out_2804614215594747713[8] = -nom_x[8] + true_x[8];
   out_2804614215594747713[9] = -nom_x[9] + true_x[9];
   out_2804614215594747713[10] = -nom_x[10] + true_x[10];
   out_2804614215594747713[11] = -nom_x[11] + true_x[11];
   out_2804614215594747713[12] = -nom_x[12] + true_x[12];
   out_2804614215594747713[13] = -nom_x[13] + true_x[13];
   out_2804614215594747713[14] = -nom_x[14] + true_x[14];
   out_2804614215594747713[15] = -nom_x[15] + true_x[15];
   out_2804614215594747713[16] = -nom_x[16] + true_x[16];
   out_2804614215594747713[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_7541066455319501852) {
   out_7541066455319501852[0] = 1.0;
   out_7541066455319501852[1] = 0.0;
   out_7541066455319501852[2] = 0.0;
   out_7541066455319501852[3] = 0.0;
   out_7541066455319501852[4] = 0.0;
   out_7541066455319501852[5] = 0.0;
   out_7541066455319501852[6] = 0.0;
   out_7541066455319501852[7] = 0.0;
   out_7541066455319501852[8] = 0.0;
   out_7541066455319501852[9] = 0.0;
   out_7541066455319501852[10] = 0.0;
   out_7541066455319501852[11] = 0.0;
   out_7541066455319501852[12] = 0.0;
   out_7541066455319501852[13] = 0.0;
   out_7541066455319501852[14] = 0.0;
   out_7541066455319501852[15] = 0.0;
   out_7541066455319501852[16] = 0.0;
   out_7541066455319501852[17] = 0.0;
   out_7541066455319501852[18] = 0.0;
   out_7541066455319501852[19] = 1.0;
   out_7541066455319501852[20] = 0.0;
   out_7541066455319501852[21] = 0.0;
   out_7541066455319501852[22] = 0.0;
   out_7541066455319501852[23] = 0.0;
   out_7541066455319501852[24] = 0.0;
   out_7541066455319501852[25] = 0.0;
   out_7541066455319501852[26] = 0.0;
   out_7541066455319501852[27] = 0.0;
   out_7541066455319501852[28] = 0.0;
   out_7541066455319501852[29] = 0.0;
   out_7541066455319501852[30] = 0.0;
   out_7541066455319501852[31] = 0.0;
   out_7541066455319501852[32] = 0.0;
   out_7541066455319501852[33] = 0.0;
   out_7541066455319501852[34] = 0.0;
   out_7541066455319501852[35] = 0.0;
   out_7541066455319501852[36] = 0.0;
   out_7541066455319501852[37] = 0.0;
   out_7541066455319501852[38] = 1.0;
   out_7541066455319501852[39] = 0.0;
   out_7541066455319501852[40] = 0.0;
   out_7541066455319501852[41] = 0.0;
   out_7541066455319501852[42] = 0.0;
   out_7541066455319501852[43] = 0.0;
   out_7541066455319501852[44] = 0.0;
   out_7541066455319501852[45] = 0.0;
   out_7541066455319501852[46] = 0.0;
   out_7541066455319501852[47] = 0.0;
   out_7541066455319501852[48] = 0.0;
   out_7541066455319501852[49] = 0.0;
   out_7541066455319501852[50] = 0.0;
   out_7541066455319501852[51] = 0.0;
   out_7541066455319501852[52] = 0.0;
   out_7541066455319501852[53] = 0.0;
   out_7541066455319501852[54] = 0.0;
   out_7541066455319501852[55] = 0.0;
   out_7541066455319501852[56] = 0.0;
   out_7541066455319501852[57] = 1.0;
   out_7541066455319501852[58] = 0.0;
   out_7541066455319501852[59] = 0.0;
   out_7541066455319501852[60] = 0.0;
   out_7541066455319501852[61] = 0.0;
   out_7541066455319501852[62] = 0.0;
   out_7541066455319501852[63] = 0.0;
   out_7541066455319501852[64] = 0.0;
   out_7541066455319501852[65] = 0.0;
   out_7541066455319501852[66] = 0.0;
   out_7541066455319501852[67] = 0.0;
   out_7541066455319501852[68] = 0.0;
   out_7541066455319501852[69] = 0.0;
   out_7541066455319501852[70] = 0.0;
   out_7541066455319501852[71] = 0.0;
   out_7541066455319501852[72] = 0.0;
   out_7541066455319501852[73] = 0.0;
   out_7541066455319501852[74] = 0.0;
   out_7541066455319501852[75] = 0.0;
   out_7541066455319501852[76] = 1.0;
   out_7541066455319501852[77] = 0.0;
   out_7541066455319501852[78] = 0.0;
   out_7541066455319501852[79] = 0.0;
   out_7541066455319501852[80] = 0.0;
   out_7541066455319501852[81] = 0.0;
   out_7541066455319501852[82] = 0.0;
   out_7541066455319501852[83] = 0.0;
   out_7541066455319501852[84] = 0.0;
   out_7541066455319501852[85] = 0.0;
   out_7541066455319501852[86] = 0.0;
   out_7541066455319501852[87] = 0.0;
   out_7541066455319501852[88] = 0.0;
   out_7541066455319501852[89] = 0.0;
   out_7541066455319501852[90] = 0.0;
   out_7541066455319501852[91] = 0.0;
   out_7541066455319501852[92] = 0.0;
   out_7541066455319501852[93] = 0.0;
   out_7541066455319501852[94] = 0.0;
   out_7541066455319501852[95] = 1.0;
   out_7541066455319501852[96] = 0.0;
   out_7541066455319501852[97] = 0.0;
   out_7541066455319501852[98] = 0.0;
   out_7541066455319501852[99] = 0.0;
   out_7541066455319501852[100] = 0.0;
   out_7541066455319501852[101] = 0.0;
   out_7541066455319501852[102] = 0.0;
   out_7541066455319501852[103] = 0.0;
   out_7541066455319501852[104] = 0.0;
   out_7541066455319501852[105] = 0.0;
   out_7541066455319501852[106] = 0.0;
   out_7541066455319501852[107] = 0.0;
   out_7541066455319501852[108] = 0.0;
   out_7541066455319501852[109] = 0.0;
   out_7541066455319501852[110] = 0.0;
   out_7541066455319501852[111] = 0.0;
   out_7541066455319501852[112] = 0.0;
   out_7541066455319501852[113] = 0.0;
   out_7541066455319501852[114] = 1.0;
   out_7541066455319501852[115] = 0.0;
   out_7541066455319501852[116] = 0.0;
   out_7541066455319501852[117] = 0.0;
   out_7541066455319501852[118] = 0.0;
   out_7541066455319501852[119] = 0.0;
   out_7541066455319501852[120] = 0.0;
   out_7541066455319501852[121] = 0.0;
   out_7541066455319501852[122] = 0.0;
   out_7541066455319501852[123] = 0.0;
   out_7541066455319501852[124] = 0.0;
   out_7541066455319501852[125] = 0.0;
   out_7541066455319501852[126] = 0.0;
   out_7541066455319501852[127] = 0.0;
   out_7541066455319501852[128] = 0.0;
   out_7541066455319501852[129] = 0.0;
   out_7541066455319501852[130] = 0.0;
   out_7541066455319501852[131] = 0.0;
   out_7541066455319501852[132] = 0.0;
   out_7541066455319501852[133] = 1.0;
   out_7541066455319501852[134] = 0.0;
   out_7541066455319501852[135] = 0.0;
   out_7541066455319501852[136] = 0.0;
   out_7541066455319501852[137] = 0.0;
   out_7541066455319501852[138] = 0.0;
   out_7541066455319501852[139] = 0.0;
   out_7541066455319501852[140] = 0.0;
   out_7541066455319501852[141] = 0.0;
   out_7541066455319501852[142] = 0.0;
   out_7541066455319501852[143] = 0.0;
   out_7541066455319501852[144] = 0.0;
   out_7541066455319501852[145] = 0.0;
   out_7541066455319501852[146] = 0.0;
   out_7541066455319501852[147] = 0.0;
   out_7541066455319501852[148] = 0.0;
   out_7541066455319501852[149] = 0.0;
   out_7541066455319501852[150] = 0.0;
   out_7541066455319501852[151] = 0.0;
   out_7541066455319501852[152] = 1.0;
   out_7541066455319501852[153] = 0.0;
   out_7541066455319501852[154] = 0.0;
   out_7541066455319501852[155] = 0.0;
   out_7541066455319501852[156] = 0.0;
   out_7541066455319501852[157] = 0.0;
   out_7541066455319501852[158] = 0.0;
   out_7541066455319501852[159] = 0.0;
   out_7541066455319501852[160] = 0.0;
   out_7541066455319501852[161] = 0.0;
   out_7541066455319501852[162] = 0.0;
   out_7541066455319501852[163] = 0.0;
   out_7541066455319501852[164] = 0.0;
   out_7541066455319501852[165] = 0.0;
   out_7541066455319501852[166] = 0.0;
   out_7541066455319501852[167] = 0.0;
   out_7541066455319501852[168] = 0.0;
   out_7541066455319501852[169] = 0.0;
   out_7541066455319501852[170] = 0.0;
   out_7541066455319501852[171] = 1.0;
   out_7541066455319501852[172] = 0.0;
   out_7541066455319501852[173] = 0.0;
   out_7541066455319501852[174] = 0.0;
   out_7541066455319501852[175] = 0.0;
   out_7541066455319501852[176] = 0.0;
   out_7541066455319501852[177] = 0.0;
   out_7541066455319501852[178] = 0.0;
   out_7541066455319501852[179] = 0.0;
   out_7541066455319501852[180] = 0.0;
   out_7541066455319501852[181] = 0.0;
   out_7541066455319501852[182] = 0.0;
   out_7541066455319501852[183] = 0.0;
   out_7541066455319501852[184] = 0.0;
   out_7541066455319501852[185] = 0.0;
   out_7541066455319501852[186] = 0.0;
   out_7541066455319501852[187] = 0.0;
   out_7541066455319501852[188] = 0.0;
   out_7541066455319501852[189] = 0.0;
   out_7541066455319501852[190] = 1.0;
   out_7541066455319501852[191] = 0.0;
   out_7541066455319501852[192] = 0.0;
   out_7541066455319501852[193] = 0.0;
   out_7541066455319501852[194] = 0.0;
   out_7541066455319501852[195] = 0.0;
   out_7541066455319501852[196] = 0.0;
   out_7541066455319501852[197] = 0.0;
   out_7541066455319501852[198] = 0.0;
   out_7541066455319501852[199] = 0.0;
   out_7541066455319501852[200] = 0.0;
   out_7541066455319501852[201] = 0.0;
   out_7541066455319501852[202] = 0.0;
   out_7541066455319501852[203] = 0.0;
   out_7541066455319501852[204] = 0.0;
   out_7541066455319501852[205] = 0.0;
   out_7541066455319501852[206] = 0.0;
   out_7541066455319501852[207] = 0.0;
   out_7541066455319501852[208] = 0.0;
   out_7541066455319501852[209] = 1.0;
   out_7541066455319501852[210] = 0.0;
   out_7541066455319501852[211] = 0.0;
   out_7541066455319501852[212] = 0.0;
   out_7541066455319501852[213] = 0.0;
   out_7541066455319501852[214] = 0.0;
   out_7541066455319501852[215] = 0.0;
   out_7541066455319501852[216] = 0.0;
   out_7541066455319501852[217] = 0.0;
   out_7541066455319501852[218] = 0.0;
   out_7541066455319501852[219] = 0.0;
   out_7541066455319501852[220] = 0.0;
   out_7541066455319501852[221] = 0.0;
   out_7541066455319501852[222] = 0.0;
   out_7541066455319501852[223] = 0.0;
   out_7541066455319501852[224] = 0.0;
   out_7541066455319501852[225] = 0.0;
   out_7541066455319501852[226] = 0.0;
   out_7541066455319501852[227] = 0.0;
   out_7541066455319501852[228] = 1.0;
   out_7541066455319501852[229] = 0.0;
   out_7541066455319501852[230] = 0.0;
   out_7541066455319501852[231] = 0.0;
   out_7541066455319501852[232] = 0.0;
   out_7541066455319501852[233] = 0.0;
   out_7541066455319501852[234] = 0.0;
   out_7541066455319501852[235] = 0.0;
   out_7541066455319501852[236] = 0.0;
   out_7541066455319501852[237] = 0.0;
   out_7541066455319501852[238] = 0.0;
   out_7541066455319501852[239] = 0.0;
   out_7541066455319501852[240] = 0.0;
   out_7541066455319501852[241] = 0.0;
   out_7541066455319501852[242] = 0.0;
   out_7541066455319501852[243] = 0.0;
   out_7541066455319501852[244] = 0.0;
   out_7541066455319501852[245] = 0.0;
   out_7541066455319501852[246] = 0.0;
   out_7541066455319501852[247] = 1.0;
   out_7541066455319501852[248] = 0.0;
   out_7541066455319501852[249] = 0.0;
   out_7541066455319501852[250] = 0.0;
   out_7541066455319501852[251] = 0.0;
   out_7541066455319501852[252] = 0.0;
   out_7541066455319501852[253] = 0.0;
   out_7541066455319501852[254] = 0.0;
   out_7541066455319501852[255] = 0.0;
   out_7541066455319501852[256] = 0.0;
   out_7541066455319501852[257] = 0.0;
   out_7541066455319501852[258] = 0.0;
   out_7541066455319501852[259] = 0.0;
   out_7541066455319501852[260] = 0.0;
   out_7541066455319501852[261] = 0.0;
   out_7541066455319501852[262] = 0.0;
   out_7541066455319501852[263] = 0.0;
   out_7541066455319501852[264] = 0.0;
   out_7541066455319501852[265] = 0.0;
   out_7541066455319501852[266] = 1.0;
   out_7541066455319501852[267] = 0.0;
   out_7541066455319501852[268] = 0.0;
   out_7541066455319501852[269] = 0.0;
   out_7541066455319501852[270] = 0.0;
   out_7541066455319501852[271] = 0.0;
   out_7541066455319501852[272] = 0.0;
   out_7541066455319501852[273] = 0.0;
   out_7541066455319501852[274] = 0.0;
   out_7541066455319501852[275] = 0.0;
   out_7541066455319501852[276] = 0.0;
   out_7541066455319501852[277] = 0.0;
   out_7541066455319501852[278] = 0.0;
   out_7541066455319501852[279] = 0.0;
   out_7541066455319501852[280] = 0.0;
   out_7541066455319501852[281] = 0.0;
   out_7541066455319501852[282] = 0.0;
   out_7541066455319501852[283] = 0.0;
   out_7541066455319501852[284] = 0.0;
   out_7541066455319501852[285] = 1.0;
   out_7541066455319501852[286] = 0.0;
   out_7541066455319501852[287] = 0.0;
   out_7541066455319501852[288] = 0.0;
   out_7541066455319501852[289] = 0.0;
   out_7541066455319501852[290] = 0.0;
   out_7541066455319501852[291] = 0.0;
   out_7541066455319501852[292] = 0.0;
   out_7541066455319501852[293] = 0.0;
   out_7541066455319501852[294] = 0.0;
   out_7541066455319501852[295] = 0.0;
   out_7541066455319501852[296] = 0.0;
   out_7541066455319501852[297] = 0.0;
   out_7541066455319501852[298] = 0.0;
   out_7541066455319501852[299] = 0.0;
   out_7541066455319501852[300] = 0.0;
   out_7541066455319501852[301] = 0.0;
   out_7541066455319501852[302] = 0.0;
   out_7541066455319501852[303] = 0.0;
   out_7541066455319501852[304] = 1.0;
   out_7541066455319501852[305] = 0.0;
   out_7541066455319501852[306] = 0.0;
   out_7541066455319501852[307] = 0.0;
   out_7541066455319501852[308] = 0.0;
   out_7541066455319501852[309] = 0.0;
   out_7541066455319501852[310] = 0.0;
   out_7541066455319501852[311] = 0.0;
   out_7541066455319501852[312] = 0.0;
   out_7541066455319501852[313] = 0.0;
   out_7541066455319501852[314] = 0.0;
   out_7541066455319501852[315] = 0.0;
   out_7541066455319501852[316] = 0.0;
   out_7541066455319501852[317] = 0.0;
   out_7541066455319501852[318] = 0.0;
   out_7541066455319501852[319] = 0.0;
   out_7541066455319501852[320] = 0.0;
   out_7541066455319501852[321] = 0.0;
   out_7541066455319501852[322] = 0.0;
   out_7541066455319501852[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_5412902972538722057) {
   out_5412902972538722057[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_5412902972538722057[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_5412902972538722057[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_5412902972538722057[3] = dt*state[12] + state[3];
   out_5412902972538722057[4] = dt*state[13] + state[4];
   out_5412902972538722057[5] = dt*state[14] + state[5];
   out_5412902972538722057[6] = state[6];
   out_5412902972538722057[7] = state[7];
   out_5412902972538722057[8] = state[8];
   out_5412902972538722057[9] = state[9];
   out_5412902972538722057[10] = state[10];
   out_5412902972538722057[11] = state[11];
   out_5412902972538722057[12] = state[12];
   out_5412902972538722057[13] = state[13];
   out_5412902972538722057[14] = state[14];
   out_5412902972538722057[15] = state[15];
   out_5412902972538722057[16] = state[16];
   out_5412902972538722057[17] = state[17];
}
void F_fun(double *state, double dt, double *out_4135490942282326878) {
   out_4135490942282326878[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4135490942282326878[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4135490942282326878[2] = 0;
   out_4135490942282326878[3] = 0;
   out_4135490942282326878[4] = 0;
   out_4135490942282326878[5] = 0;
   out_4135490942282326878[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4135490942282326878[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4135490942282326878[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4135490942282326878[9] = 0;
   out_4135490942282326878[10] = 0;
   out_4135490942282326878[11] = 0;
   out_4135490942282326878[12] = 0;
   out_4135490942282326878[13] = 0;
   out_4135490942282326878[14] = 0;
   out_4135490942282326878[15] = 0;
   out_4135490942282326878[16] = 0;
   out_4135490942282326878[17] = 0;
   out_4135490942282326878[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4135490942282326878[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4135490942282326878[20] = 0;
   out_4135490942282326878[21] = 0;
   out_4135490942282326878[22] = 0;
   out_4135490942282326878[23] = 0;
   out_4135490942282326878[24] = 0;
   out_4135490942282326878[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4135490942282326878[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4135490942282326878[27] = 0;
   out_4135490942282326878[28] = 0;
   out_4135490942282326878[29] = 0;
   out_4135490942282326878[30] = 0;
   out_4135490942282326878[31] = 0;
   out_4135490942282326878[32] = 0;
   out_4135490942282326878[33] = 0;
   out_4135490942282326878[34] = 0;
   out_4135490942282326878[35] = 0;
   out_4135490942282326878[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4135490942282326878[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4135490942282326878[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4135490942282326878[39] = 0;
   out_4135490942282326878[40] = 0;
   out_4135490942282326878[41] = 0;
   out_4135490942282326878[42] = 0;
   out_4135490942282326878[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4135490942282326878[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4135490942282326878[45] = 0;
   out_4135490942282326878[46] = 0;
   out_4135490942282326878[47] = 0;
   out_4135490942282326878[48] = 0;
   out_4135490942282326878[49] = 0;
   out_4135490942282326878[50] = 0;
   out_4135490942282326878[51] = 0;
   out_4135490942282326878[52] = 0;
   out_4135490942282326878[53] = 0;
   out_4135490942282326878[54] = 0;
   out_4135490942282326878[55] = 0;
   out_4135490942282326878[56] = 0;
   out_4135490942282326878[57] = 1;
   out_4135490942282326878[58] = 0;
   out_4135490942282326878[59] = 0;
   out_4135490942282326878[60] = 0;
   out_4135490942282326878[61] = 0;
   out_4135490942282326878[62] = 0;
   out_4135490942282326878[63] = 0;
   out_4135490942282326878[64] = 0;
   out_4135490942282326878[65] = 0;
   out_4135490942282326878[66] = dt;
   out_4135490942282326878[67] = 0;
   out_4135490942282326878[68] = 0;
   out_4135490942282326878[69] = 0;
   out_4135490942282326878[70] = 0;
   out_4135490942282326878[71] = 0;
   out_4135490942282326878[72] = 0;
   out_4135490942282326878[73] = 0;
   out_4135490942282326878[74] = 0;
   out_4135490942282326878[75] = 0;
   out_4135490942282326878[76] = 1;
   out_4135490942282326878[77] = 0;
   out_4135490942282326878[78] = 0;
   out_4135490942282326878[79] = 0;
   out_4135490942282326878[80] = 0;
   out_4135490942282326878[81] = 0;
   out_4135490942282326878[82] = 0;
   out_4135490942282326878[83] = 0;
   out_4135490942282326878[84] = 0;
   out_4135490942282326878[85] = dt;
   out_4135490942282326878[86] = 0;
   out_4135490942282326878[87] = 0;
   out_4135490942282326878[88] = 0;
   out_4135490942282326878[89] = 0;
   out_4135490942282326878[90] = 0;
   out_4135490942282326878[91] = 0;
   out_4135490942282326878[92] = 0;
   out_4135490942282326878[93] = 0;
   out_4135490942282326878[94] = 0;
   out_4135490942282326878[95] = 1;
   out_4135490942282326878[96] = 0;
   out_4135490942282326878[97] = 0;
   out_4135490942282326878[98] = 0;
   out_4135490942282326878[99] = 0;
   out_4135490942282326878[100] = 0;
   out_4135490942282326878[101] = 0;
   out_4135490942282326878[102] = 0;
   out_4135490942282326878[103] = 0;
   out_4135490942282326878[104] = dt;
   out_4135490942282326878[105] = 0;
   out_4135490942282326878[106] = 0;
   out_4135490942282326878[107] = 0;
   out_4135490942282326878[108] = 0;
   out_4135490942282326878[109] = 0;
   out_4135490942282326878[110] = 0;
   out_4135490942282326878[111] = 0;
   out_4135490942282326878[112] = 0;
   out_4135490942282326878[113] = 0;
   out_4135490942282326878[114] = 1;
   out_4135490942282326878[115] = 0;
   out_4135490942282326878[116] = 0;
   out_4135490942282326878[117] = 0;
   out_4135490942282326878[118] = 0;
   out_4135490942282326878[119] = 0;
   out_4135490942282326878[120] = 0;
   out_4135490942282326878[121] = 0;
   out_4135490942282326878[122] = 0;
   out_4135490942282326878[123] = 0;
   out_4135490942282326878[124] = 0;
   out_4135490942282326878[125] = 0;
   out_4135490942282326878[126] = 0;
   out_4135490942282326878[127] = 0;
   out_4135490942282326878[128] = 0;
   out_4135490942282326878[129] = 0;
   out_4135490942282326878[130] = 0;
   out_4135490942282326878[131] = 0;
   out_4135490942282326878[132] = 0;
   out_4135490942282326878[133] = 1;
   out_4135490942282326878[134] = 0;
   out_4135490942282326878[135] = 0;
   out_4135490942282326878[136] = 0;
   out_4135490942282326878[137] = 0;
   out_4135490942282326878[138] = 0;
   out_4135490942282326878[139] = 0;
   out_4135490942282326878[140] = 0;
   out_4135490942282326878[141] = 0;
   out_4135490942282326878[142] = 0;
   out_4135490942282326878[143] = 0;
   out_4135490942282326878[144] = 0;
   out_4135490942282326878[145] = 0;
   out_4135490942282326878[146] = 0;
   out_4135490942282326878[147] = 0;
   out_4135490942282326878[148] = 0;
   out_4135490942282326878[149] = 0;
   out_4135490942282326878[150] = 0;
   out_4135490942282326878[151] = 0;
   out_4135490942282326878[152] = 1;
   out_4135490942282326878[153] = 0;
   out_4135490942282326878[154] = 0;
   out_4135490942282326878[155] = 0;
   out_4135490942282326878[156] = 0;
   out_4135490942282326878[157] = 0;
   out_4135490942282326878[158] = 0;
   out_4135490942282326878[159] = 0;
   out_4135490942282326878[160] = 0;
   out_4135490942282326878[161] = 0;
   out_4135490942282326878[162] = 0;
   out_4135490942282326878[163] = 0;
   out_4135490942282326878[164] = 0;
   out_4135490942282326878[165] = 0;
   out_4135490942282326878[166] = 0;
   out_4135490942282326878[167] = 0;
   out_4135490942282326878[168] = 0;
   out_4135490942282326878[169] = 0;
   out_4135490942282326878[170] = 0;
   out_4135490942282326878[171] = 1;
   out_4135490942282326878[172] = 0;
   out_4135490942282326878[173] = 0;
   out_4135490942282326878[174] = 0;
   out_4135490942282326878[175] = 0;
   out_4135490942282326878[176] = 0;
   out_4135490942282326878[177] = 0;
   out_4135490942282326878[178] = 0;
   out_4135490942282326878[179] = 0;
   out_4135490942282326878[180] = 0;
   out_4135490942282326878[181] = 0;
   out_4135490942282326878[182] = 0;
   out_4135490942282326878[183] = 0;
   out_4135490942282326878[184] = 0;
   out_4135490942282326878[185] = 0;
   out_4135490942282326878[186] = 0;
   out_4135490942282326878[187] = 0;
   out_4135490942282326878[188] = 0;
   out_4135490942282326878[189] = 0;
   out_4135490942282326878[190] = 1;
   out_4135490942282326878[191] = 0;
   out_4135490942282326878[192] = 0;
   out_4135490942282326878[193] = 0;
   out_4135490942282326878[194] = 0;
   out_4135490942282326878[195] = 0;
   out_4135490942282326878[196] = 0;
   out_4135490942282326878[197] = 0;
   out_4135490942282326878[198] = 0;
   out_4135490942282326878[199] = 0;
   out_4135490942282326878[200] = 0;
   out_4135490942282326878[201] = 0;
   out_4135490942282326878[202] = 0;
   out_4135490942282326878[203] = 0;
   out_4135490942282326878[204] = 0;
   out_4135490942282326878[205] = 0;
   out_4135490942282326878[206] = 0;
   out_4135490942282326878[207] = 0;
   out_4135490942282326878[208] = 0;
   out_4135490942282326878[209] = 1;
   out_4135490942282326878[210] = 0;
   out_4135490942282326878[211] = 0;
   out_4135490942282326878[212] = 0;
   out_4135490942282326878[213] = 0;
   out_4135490942282326878[214] = 0;
   out_4135490942282326878[215] = 0;
   out_4135490942282326878[216] = 0;
   out_4135490942282326878[217] = 0;
   out_4135490942282326878[218] = 0;
   out_4135490942282326878[219] = 0;
   out_4135490942282326878[220] = 0;
   out_4135490942282326878[221] = 0;
   out_4135490942282326878[222] = 0;
   out_4135490942282326878[223] = 0;
   out_4135490942282326878[224] = 0;
   out_4135490942282326878[225] = 0;
   out_4135490942282326878[226] = 0;
   out_4135490942282326878[227] = 0;
   out_4135490942282326878[228] = 1;
   out_4135490942282326878[229] = 0;
   out_4135490942282326878[230] = 0;
   out_4135490942282326878[231] = 0;
   out_4135490942282326878[232] = 0;
   out_4135490942282326878[233] = 0;
   out_4135490942282326878[234] = 0;
   out_4135490942282326878[235] = 0;
   out_4135490942282326878[236] = 0;
   out_4135490942282326878[237] = 0;
   out_4135490942282326878[238] = 0;
   out_4135490942282326878[239] = 0;
   out_4135490942282326878[240] = 0;
   out_4135490942282326878[241] = 0;
   out_4135490942282326878[242] = 0;
   out_4135490942282326878[243] = 0;
   out_4135490942282326878[244] = 0;
   out_4135490942282326878[245] = 0;
   out_4135490942282326878[246] = 0;
   out_4135490942282326878[247] = 1;
   out_4135490942282326878[248] = 0;
   out_4135490942282326878[249] = 0;
   out_4135490942282326878[250] = 0;
   out_4135490942282326878[251] = 0;
   out_4135490942282326878[252] = 0;
   out_4135490942282326878[253] = 0;
   out_4135490942282326878[254] = 0;
   out_4135490942282326878[255] = 0;
   out_4135490942282326878[256] = 0;
   out_4135490942282326878[257] = 0;
   out_4135490942282326878[258] = 0;
   out_4135490942282326878[259] = 0;
   out_4135490942282326878[260] = 0;
   out_4135490942282326878[261] = 0;
   out_4135490942282326878[262] = 0;
   out_4135490942282326878[263] = 0;
   out_4135490942282326878[264] = 0;
   out_4135490942282326878[265] = 0;
   out_4135490942282326878[266] = 1;
   out_4135490942282326878[267] = 0;
   out_4135490942282326878[268] = 0;
   out_4135490942282326878[269] = 0;
   out_4135490942282326878[270] = 0;
   out_4135490942282326878[271] = 0;
   out_4135490942282326878[272] = 0;
   out_4135490942282326878[273] = 0;
   out_4135490942282326878[274] = 0;
   out_4135490942282326878[275] = 0;
   out_4135490942282326878[276] = 0;
   out_4135490942282326878[277] = 0;
   out_4135490942282326878[278] = 0;
   out_4135490942282326878[279] = 0;
   out_4135490942282326878[280] = 0;
   out_4135490942282326878[281] = 0;
   out_4135490942282326878[282] = 0;
   out_4135490942282326878[283] = 0;
   out_4135490942282326878[284] = 0;
   out_4135490942282326878[285] = 1;
   out_4135490942282326878[286] = 0;
   out_4135490942282326878[287] = 0;
   out_4135490942282326878[288] = 0;
   out_4135490942282326878[289] = 0;
   out_4135490942282326878[290] = 0;
   out_4135490942282326878[291] = 0;
   out_4135490942282326878[292] = 0;
   out_4135490942282326878[293] = 0;
   out_4135490942282326878[294] = 0;
   out_4135490942282326878[295] = 0;
   out_4135490942282326878[296] = 0;
   out_4135490942282326878[297] = 0;
   out_4135490942282326878[298] = 0;
   out_4135490942282326878[299] = 0;
   out_4135490942282326878[300] = 0;
   out_4135490942282326878[301] = 0;
   out_4135490942282326878[302] = 0;
   out_4135490942282326878[303] = 0;
   out_4135490942282326878[304] = 1;
   out_4135490942282326878[305] = 0;
   out_4135490942282326878[306] = 0;
   out_4135490942282326878[307] = 0;
   out_4135490942282326878[308] = 0;
   out_4135490942282326878[309] = 0;
   out_4135490942282326878[310] = 0;
   out_4135490942282326878[311] = 0;
   out_4135490942282326878[312] = 0;
   out_4135490942282326878[313] = 0;
   out_4135490942282326878[314] = 0;
   out_4135490942282326878[315] = 0;
   out_4135490942282326878[316] = 0;
   out_4135490942282326878[317] = 0;
   out_4135490942282326878[318] = 0;
   out_4135490942282326878[319] = 0;
   out_4135490942282326878[320] = 0;
   out_4135490942282326878[321] = 0;
   out_4135490942282326878[322] = 0;
   out_4135490942282326878[323] = 1;
}
void h_4(double *state, double *unused, double *out_8116190012950113738) {
   out_8116190012950113738[0] = state[6] + state[9];
   out_8116190012950113738[1] = state[7] + state[10];
   out_8116190012950113738[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_6343118973436603748) {
   out_6343118973436603748[0] = 0;
   out_6343118973436603748[1] = 0;
   out_6343118973436603748[2] = 0;
   out_6343118973436603748[3] = 0;
   out_6343118973436603748[4] = 0;
   out_6343118973436603748[5] = 0;
   out_6343118973436603748[6] = 1;
   out_6343118973436603748[7] = 0;
   out_6343118973436603748[8] = 0;
   out_6343118973436603748[9] = 1;
   out_6343118973436603748[10] = 0;
   out_6343118973436603748[11] = 0;
   out_6343118973436603748[12] = 0;
   out_6343118973436603748[13] = 0;
   out_6343118973436603748[14] = 0;
   out_6343118973436603748[15] = 0;
   out_6343118973436603748[16] = 0;
   out_6343118973436603748[17] = 0;
   out_6343118973436603748[18] = 0;
   out_6343118973436603748[19] = 0;
   out_6343118973436603748[20] = 0;
   out_6343118973436603748[21] = 0;
   out_6343118973436603748[22] = 0;
   out_6343118973436603748[23] = 0;
   out_6343118973436603748[24] = 0;
   out_6343118973436603748[25] = 1;
   out_6343118973436603748[26] = 0;
   out_6343118973436603748[27] = 0;
   out_6343118973436603748[28] = 1;
   out_6343118973436603748[29] = 0;
   out_6343118973436603748[30] = 0;
   out_6343118973436603748[31] = 0;
   out_6343118973436603748[32] = 0;
   out_6343118973436603748[33] = 0;
   out_6343118973436603748[34] = 0;
   out_6343118973436603748[35] = 0;
   out_6343118973436603748[36] = 0;
   out_6343118973436603748[37] = 0;
   out_6343118973436603748[38] = 0;
   out_6343118973436603748[39] = 0;
   out_6343118973436603748[40] = 0;
   out_6343118973436603748[41] = 0;
   out_6343118973436603748[42] = 0;
   out_6343118973436603748[43] = 0;
   out_6343118973436603748[44] = 1;
   out_6343118973436603748[45] = 0;
   out_6343118973436603748[46] = 0;
   out_6343118973436603748[47] = 1;
   out_6343118973436603748[48] = 0;
   out_6343118973436603748[49] = 0;
   out_6343118973436603748[50] = 0;
   out_6343118973436603748[51] = 0;
   out_6343118973436603748[52] = 0;
   out_6343118973436603748[53] = 0;
}
void h_10(double *state, double *unused, double *out_6469060532331639539) {
   out_6469060532331639539[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_6469060532331639539[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_6469060532331639539[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_169567782203585139) {
   out_169567782203585139[0] = 0;
   out_169567782203585139[1] = 9.8100000000000005*cos(state[1]);
   out_169567782203585139[2] = 0;
   out_169567782203585139[3] = 0;
   out_169567782203585139[4] = -state[8];
   out_169567782203585139[5] = state[7];
   out_169567782203585139[6] = 0;
   out_169567782203585139[7] = state[5];
   out_169567782203585139[8] = -state[4];
   out_169567782203585139[9] = 0;
   out_169567782203585139[10] = 0;
   out_169567782203585139[11] = 0;
   out_169567782203585139[12] = 1;
   out_169567782203585139[13] = 0;
   out_169567782203585139[14] = 0;
   out_169567782203585139[15] = 1;
   out_169567782203585139[16] = 0;
   out_169567782203585139[17] = 0;
   out_169567782203585139[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_169567782203585139[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_169567782203585139[20] = 0;
   out_169567782203585139[21] = state[8];
   out_169567782203585139[22] = 0;
   out_169567782203585139[23] = -state[6];
   out_169567782203585139[24] = -state[5];
   out_169567782203585139[25] = 0;
   out_169567782203585139[26] = state[3];
   out_169567782203585139[27] = 0;
   out_169567782203585139[28] = 0;
   out_169567782203585139[29] = 0;
   out_169567782203585139[30] = 0;
   out_169567782203585139[31] = 1;
   out_169567782203585139[32] = 0;
   out_169567782203585139[33] = 0;
   out_169567782203585139[34] = 1;
   out_169567782203585139[35] = 0;
   out_169567782203585139[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_169567782203585139[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_169567782203585139[38] = 0;
   out_169567782203585139[39] = -state[7];
   out_169567782203585139[40] = state[6];
   out_169567782203585139[41] = 0;
   out_169567782203585139[42] = state[4];
   out_169567782203585139[43] = -state[3];
   out_169567782203585139[44] = 0;
   out_169567782203585139[45] = 0;
   out_169567782203585139[46] = 0;
   out_169567782203585139[47] = 0;
   out_169567782203585139[48] = 0;
   out_169567782203585139[49] = 0;
   out_169567782203585139[50] = 1;
   out_169567782203585139[51] = 0;
   out_169567782203585139[52] = 0;
   out_169567782203585139[53] = 1;
}
void h_13(double *state, double *unused, double *out_6660954372923064686) {
   out_6660954372923064686[0] = state[3];
   out_6660954372923064686[1] = state[4];
   out_6660954372923064686[2] = state[5];
}
void H_13(double *state, double *unused, double *out_8269869636970423844) {
   out_8269869636970423844[0] = 0;
   out_8269869636970423844[1] = 0;
   out_8269869636970423844[2] = 0;
   out_8269869636970423844[3] = 1;
   out_8269869636970423844[4] = 0;
   out_8269869636970423844[5] = 0;
   out_8269869636970423844[6] = 0;
   out_8269869636970423844[7] = 0;
   out_8269869636970423844[8] = 0;
   out_8269869636970423844[9] = 0;
   out_8269869636970423844[10] = 0;
   out_8269869636970423844[11] = 0;
   out_8269869636970423844[12] = 0;
   out_8269869636970423844[13] = 0;
   out_8269869636970423844[14] = 0;
   out_8269869636970423844[15] = 0;
   out_8269869636970423844[16] = 0;
   out_8269869636970423844[17] = 0;
   out_8269869636970423844[18] = 0;
   out_8269869636970423844[19] = 0;
   out_8269869636970423844[20] = 0;
   out_8269869636970423844[21] = 0;
   out_8269869636970423844[22] = 1;
   out_8269869636970423844[23] = 0;
   out_8269869636970423844[24] = 0;
   out_8269869636970423844[25] = 0;
   out_8269869636970423844[26] = 0;
   out_8269869636970423844[27] = 0;
   out_8269869636970423844[28] = 0;
   out_8269869636970423844[29] = 0;
   out_8269869636970423844[30] = 0;
   out_8269869636970423844[31] = 0;
   out_8269869636970423844[32] = 0;
   out_8269869636970423844[33] = 0;
   out_8269869636970423844[34] = 0;
   out_8269869636970423844[35] = 0;
   out_8269869636970423844[36] = 0;
   out_8269869636970423844[37] = 0;
   out_8269869636970423844[38] = 0;
   out_8269869636970423844[39] = 0;
   out_8269869636970423844[40] = 0;
   out_8269869636970423844[41] = 1;
   out_8269869636970423844[42] = 0;
   out_8269869636970423844[43] = 0;
   out_8269869636970423844[44] = 0;
   out_8269869636970423844[45] = 0;
   out_8269869636970423844[46] = 0;
   out_8269869636970423844[47] = 0;
   out_8269869636970423844[48] = 0;
   out_8269869636970423844[49] = 0;
   out_8269869636970423844[50] = 0;
   out_8269869636970423844[51] = 0;
   out_8269869636970423844[52] = 0;
   out_8269869636970423844[53] = 0;
}
void h_14(double *state, double *unused, double *out_8062209303900826705) {
   out_8062209303900826705[0] = state[6];
   out_8062209303900826705[1] = state[7];
   out_8062209303900826705[2] = state[8];
}
void H_14(double *state, double *unused, double *out_9020836667977575572) {
   out_9020836667977575572[0] = 0;
   out_9020836667977575572[1] = 0;
   out_9020836667977575572[2] = 0;
   out_9020836667977575572[3] = 0;
   out_9020836667977575572[4] = 0;
   out_9020836667977575572[5] = 0;
   out_9020836667977575572[6] = 1;
   out_9020836667977575572[7] = 0;
   out_9020836667977575572[8] = 0;
   out_9020836667977575572[9] = 0;
   out_9020836667977575572[10] = 0;
   out_9020836667977575572[11] = 0;
   out_9020836667977575572[12] = 0;
   out_9020836667977575572[13] = 0;
   out_9020836667977575572[14] = 0;
   out_9020836667977575572[15] = 0;
   out_9020836667977575572[16] = 0;
   out_9020836667977575572[17] = 0;
   out_9020836667977575572[18] = 0;
   out_9020836667977575572[19] = 0;
   out_9020836667977575572[20] = 0;
   out_9020836667977575572[21] = 0;
   out_9020836667977575572[22] = 0;
   out_9020836667977575572[23] = 0;
   out_9020836667977575572[24] = 0;
   out_9020836667977575572[25] = 1;
   out_9020836667977575572[26] = 0;
   out_9020836667977575572[27] = 0;
   out_9020836667977575572[28] = 0;
   out_9020836667977575572[29] = 0;
   out_9020836667977575572[30] = 0;
   out_9020836667977575572[31] = 0;
   out_9020836667977575572[32] = 0;
   out_9020836667977575572[33] = 0;
   out_9020836667977575572[34] = 0;
   out_9020836667977575572[35] = 0;
   out_9020836667977575572[36] = 0;
   out_9020836667977575572[37] = 0;
   out_9020836667977575572[38] = 0;
   out_9020836667977575572[39] = 0;
   out_9020836667977575572[40] = 0;
   out_9020836667977575572[41] = 0;
   out_9020836667977575572[42] = 0;
   out_9020836667977575572[43] = 0;
   out_9020836667977575572[44] = 1;
   out_9020836667977575572[45] = 0;
   out_9020836667977575572[46] = 0;
   out_9020836667977575572[47] = 0;
   out_9020836667977575572[48] = 0;
   out_9020836667977575572[49] = 0;
   out_9020836667977575572[50] = 0;
   out_9020836667977575572[51] = 0;
   out_9020836667977575572[52] = 0;
   out_9020836667977575572[53] = 0;
}
#include <eigen3/Eigen/Dense>
#include <iostream>

typedef Eigen::Matrix<double, DIM, DIM, Eigen::RowMajor> DDM;
typedef Eigen::Matrix<double, EDIM, EDIM, Eigen::RowMajor> EEM;
typedef Eigen::Matrix<double, DIM, EDIM, Eigen::RowMajor> DEM;

void predict(double *in_x, double *in_P, double *in_Q, double dt) {
  typedef Eigen::Matrix<double, MEDIM, MEDIM, Eigen::RowMajor> RRM;

  double nx[DIM] = {0};
  double in_F[EDIM*EDIM] = {0};

  // functions from sympy
  f_fun(in_x, dt, nx);
  F_fun(in_x, dt, in_F);


  EEM F(in_F);
  EEM P(in_P);
  EEM Q(in_Q);

  RRM F_main = F.topLeftCorner(MEDIM, MEDIM);
  P.topLeftCorner(MEDIM, MEDIM) = (F_main * P.topLeftCorner(MEDIM, MEDIM)) * F_main.transpose();
  P.topRightCorner(MEDIM, EDIM - MEDIM) = F_main * P.topRightCorner(MEDIM, EDIM - MEDIM);
  P.bottomLeftCorner(EDIM - MEDIM, MEDIM) = P.bottomLeftCorner(EDIM - MEDIM, MEDIM) * F_main.transpose();

  P = P + dt*Q;

  // copy out state
  memcpy(in_x, nx, DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
}

// note: extra_args dim only correct when null space projecting
// otherwise 1
template <int ZDIM, int EADIM, bool MAHA_TEST>
void update(double *in_x, double *in_P, Hfun h_fun, Hfun H_fun, Hfun Hea_fun, double *in_z, double *in_R, double *in_ea, double MAHA_THRESHOLD) {
  typedef Eigen::Matrix<double, ZDIM, ZDIM, Eigen::RowMajor> ZZM;
  typedef Eigen::Matrix<double, ZDIM, DIM, Eigen::RowMajor> ZDM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, EDIM, Eigen::RowMajor> XEM;
  //typedef Eigen::Matrix<double, EDIM, ZDIM, Eigen::RowMajor> EZM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, 1> X1M;
  typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor> XXM;

  double in_hx[ZDIM] = {0};
  double in_H[ZDIM * DIM] = {0};
  double in_H_mod[EDIM * DIM] = {0};
  double delta_x[EDIM] = {0};
  double x_new[DIM] = {0};


  // state x, P
  Eigen::Matrix<double, ZDIM, 1> z(in_z);
  EEM P(in_P);
  ZZM pre_R(in_R);

  // functions from sympy
  h_fun(in_x, in_ea, in_hx);
  H_fun(in_x, in_ea, in_H);
  ZDM pre_H(in_H);

  // get y (y = z - hx)
  Eigen::Matrix<double, ZDIM, 1> pre_y(in_hx); pre_y = z - pre_y;
  X1M y; XXM H; XXM R;
  if (Hea_fun){
    typedef Eigen::Matrix<double, ZDIM, EADIM, Eigen::RowMajor> ZAM;
    double in_Hea[ZDIM * EADIM] = {0};
    Hea_fun(in_x, in_ea, in_Hea);
    ZAM Hea(in_Hea);
    XXM A = Hea.transpose().fullPivLu().kernel();


    y = A.transpose() * pre_y;
    H = A.transpose() * pre_H;
    R = A.transpose() * pre_R * A;
  } else {
    y = pre_y;
    H = pre_H;
    R = pre_R;
  }
  // get modified H
  H_mod_fun(in_x, in_H_mod);
  DEM H_mod(in_H_mod);
  XEM H_err = H * H_mod;

  // Do mahalobis distance test
  if (MAHA_TEST){
    XXM a = (H_err * P * H_err.transpose() + R).inverse();
    double maha_dist = y.transpose() * a * y;
    if (maha_dist > MAHA_THRESHOLD){
      R = 1.0e16 * R;
    }
  }

  // Outlier resilient weighting
  double weight = 1;//(1.5)/(1 + y.squaredNorm()/R.sum());

  // kalman gains and I_KH
  XXM S = ((H_err * P) * H_err.transpose()) + R/weight;
  XEM KT = S.fullPivLu().solve(H_err * P.transpose());
  //EZM K = KT.transpose(); TODO: WHY DOES THIS NOT COMPILE?
  //EZM K = S.fullPivLu().solve(H_err * P.transpose()).transpose();
  //std::cout << "Here is the matrix rot:\n" << K << std::endl;
  EEM I_KH = Eigen::Matrix<double, EDIM, EDIM>::Identity() - (KT.transpose() * H_err);

  // update state by injecting dx
  Eigen::Matrix<double, EDIM, 1> dx(delta_x);
  dx  = (KT.transpose() * y);
  memcpy(delta_x, dx.data(), EDIM * sizeof(double));
  err_fun(in_x, delta_x, x_new);
  Eigen::Matrix<double, DIM, 1> x(x_new);

  // update cov
  P = ((I_KH * P) * I_KH.transpose()) + ((KT.transpose() * R) * KT);

  // copy out state
  memcpy(in_x, x.data(), DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
  memcpy(in_z, y.data(), y.rows() * sizeof(double));
}




}
extern "C" {

void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_4, H_4, NULL, in_z, in_R, in_ea, MAHA_THRESH_4);
}
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_10, H_10, NULL, in_z, in_R, in_ea, MAHA_THRESH_10);
}
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_13, H_13, NULL, in_z, in_R, in_ea, MAHA_THRESH_13);
}
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_14, H_14, NULL, in_z, in_R, in_ea, MAHA_THRESH_14);
}
void pose_err_fun(double *nom_x, double *delta_x, double *out_7087824784600656342) {
  err_fun(nom_x, delta_x, out_7087824784600656342);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_2804614215594747713) {
  inv_err_fun(nom_x, true_x, out_2804614215594747713);
}
void pose_H_mod_fun(double *state, double *out_7541066455319501852) {
  H_mod_fun(state, out_7541066455319501852);
}
void pose_f_fun(double *state, double dt, double *out_5412902972538722057) {
  f_fun(state,  dt, out_5412902972538722057);
}
void pose_F_fun(double *state, double dt, double *out_4135490942282326878) {
  F_fun(state,  dt, out_4135490942282326878);
}
void pose_h_4(double *state, double *unused, double *out_8116190012950113738) {
  h_4(state, unused, out_8116190012950113738);
}
void pose_H_4(double *state, double *unused, double *out_6343118973436603748) {
  H_4(state, unused, out_6343118973436603748);
}
void pose_h_10(double *state, double *unused, double *out_6469060532331639539) {
  h_10(state, unused, out_6469060532331639539);
}
void pose_H_10(double *state, double *unused, double *out_169567782203585139) {
  H_10(state, unused, out_169567782203585139);
}
void pose_h_13(double *state, double *unused, double *out_6660954372923064686) {
  h_13(state, unused, out_6660954372923064686);
}
void pose_H_13(double *state, double *unused, double *out_8269869636970423844) {
  H_13(state, unused, out_8269869636970423844);
}
void pose_h_14(double *state, double *unused, double *out_8062209303900826705) {
  h_14(state, unused, out_8062209303900826705);
}
void pose_H_14(double *state, double *unused, double *out_9020836667977575572) {
  H_14(state, unused, out_9020836667977575572);
}
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
}

const EKF pose = {
  .name = "pose",
  .kinds = { 4, 10, 13, 14 },
  .feature_kinds = {  },
  .f_fun = pose_f_fun,
  .F_fun = pose_F_fun,
  .err_fun = pose_err_fun,
  .inv_err_fun = pose_inv_err_fun,
  .H_mod_fun = pose_H_mod_fun,
  .predict = pose_predict,
  .hs = {
    { 4, pose_h_4 },
    { 10, pose_h_10 },
    { 13, pose_h_13 },
    { 14, pose_h_14 },
  },
  .Hs = {
    { 4, pose_H_4 },
    { 10, pose_H_10 },
    { 13, pose_H_13 },
    { 14, pose_H_14 },
  },
  .updates = {
    { 4, pose_update_4 },
    { 10, pose_update_10 },
    { 13, pose_update_13 },
    { 14, pose_update_14 },
  },
  .Hes = {
  },
  .sets = {
  },
  .extra_routines = {
  },
};

ekf_lib_init(pose)
