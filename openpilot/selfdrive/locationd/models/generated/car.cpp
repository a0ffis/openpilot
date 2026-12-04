#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

double rotational_inertia;

void set_rotational_inertia(double x){ rotational_inertia = x;}

double center_to_front;

void set_center_to_front(double x){ center_to_front = x;}

double center_to_rear;

void set_center_to_rear(double x){ center_to_rear = x;}

double stiffness_front;

void set_stiffness_front(double x){ stiffness_front = x;}

double stiffness_rear;

void set_stiffness_rear(double x){ stiffness_rear = x;}
const static double MAHA_THRESH_25 = 3.8414588206941227;
const static double MAHA_THRESH_24 = 5.991464547107981;
const static double MAHA_THRESH_30 = 3.8414588206941227;
const static double MAHA_THRESH_26 = 3.8414588206941227;
const static double MAHA_THRESH_27 = 3.8414588206941227;
const static double MAHA_THRESH_29 = 3.8414588206941227;
const static double MAHA_THRESH_28 = 3.8414588206941227;
const static double MAHA_THRESH_31 = 3.8414588206941227;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_4417761323119331107) {
   out_4417761323119331107[0] = delta_x[0] + nom_x[0];
   out_4417761323119331107[1] = delta_x[1] + nom_x[1];
   out_4417761323119331107[2] = delta_x[2] + nom_x[2];
   out_4417761323119331107[3] = delta_x[3] + nom_x[3];
   out_4417761323119331107[4] = delta_x[4] + nom_x[4];
   out_4417761323119331107[5] = delta_x[5] + nom_x[5];
   out_4417761323119331107[6] = delta_x[6] + nom_x[6];
   out_4417761323119331107[7] = delta_x[7] + nom_x[7];
   out_4417761323119331107[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_8077599860673998745) {
   out_8077599860673998745[0] = -nom_x[0] + true_x[0];
   out_8077599860673998745[1] = -nom_x[1] + true_x[1];
   out_8077599860673998745[2] = -nom_x[2] + true_x[2];
   out_8077599860673998745[3] = -nom_x[3] + true_x[3];
   out_8077599860673998745[4] = -nom_x[4] + true_x[4];
   out_8077599860673998745[5] = -nom_x[5] + true_x[5];
   out_8077599860673998745[6] = -nom_x[6] + true_x[6];
   out_8077599860673998745[7] = -nom_x[7] + true_x[7];
   out_8077599860673998745[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_5545644288222548097) {
   out_5545644288222548097[0] = 1.0;
   out_5545644288222548097[1] = 0.0;
   out_5545644288222548097[2] = 0.0;
   out_5545644288222548097[3] = 0.0;
   out_5545644288222548097[4] = 0.0;
   out_5545644288222548097[5] = 0.0;
   out_5545644288222548097[6] = 0.0;
   out_5545644288222548097[7] = 0.0;
   out_5545644288222548097[8] = 0.0;
   out_5545644288222548097[9] = 0.0;
   out_5545644288222548097[10] = 1.0;
   out_5545644288222548097[11] = 0.0;
   out_5545644288222548097[12] = 0.0;
   out_5545644288222548097[13] = 0.0;
   out_5545644288222548097[14] = 0.0;
   out_5545644288222548097[15] = 0.0;
   out_5545644288222548097[16] = 0.0;
   out_5545644288222548097[17] = 0.0;
   out_5545644288222548097[18] = 0.0;
   out_5545644288222548097[19] = 0.0;
   out_5545644288222548097[20] = 1.0;
   out_5545644288222548097[21] = 0.0;
   out_5545644288222548097[22] = 0.0;
   out_5545644288222548097[23] = 0.0;
   out_5545644288222548097[24] = 0.0;
   out_5545644288222548097[25] = 0.0;
   out_5545644288222548097[26] = 0.0;
   out_5545644288222548097[27] = 0.0;
   out_5545644288222548097[28] = 0.0;
   out_5545644288222548097[29] = 0.0;
   out_5545644288222548097[30] = 1.0;
   out_5545644288222548097[31] = 0.0;
   out_5545644288222548097[32] = 0.0;
   out_5545644288222548097[33] = 0.0;
   out_5545644288222548097[34] = 0.0;
   out_5545644288222548097[35] = 0.0;
   out_5545644288222548097[36] = 0.0;
   out_5545644288222548097[37] = 0.0;
   out_5545644288222548097[38] = 0.0;
   out_5545644288222548097[39] = 0.0;
   out_5545644288222548097[40] = 1.0;
   out_5545644288222548097[41] = 0.0;
   out_5545644288222548097[42] = 0.0;
   out_5545644288222548097[43] = 0.0;
   out_5545644288222548097[44] = 0.0;
   out_5545644288222548097[45] = 0.0;
   out_5545644288222548097[46] = 0.0;
   out_5545644288222548097[47] = 0.0;
   out_5545644288222548097[48] = 0.0;
   out_5545644288222548097[49] = 0.0;
   out_5545644288222548097[50] = 1.0;
   out_5545644288222548097[51] = 0.0;
   out_5545644288222548097[52] = 0.0;
   out_5545644288222548097[53] = 0.0;
   out_5545644288222548097[54] = 0.0;
   out_5545644288222548097[55] = 0.0;
   out_5545644288222548097[56] = 0.0;
   out_5545644288222548097[57] = 0.0;
   out_5545644288222548097[58] = 0.0;
   out_5545644288222548097[59] = 0.0;
   out_5545644288222548097[60] = 1.0;
   out_5545644288222548097[61] = 0.0;
   out_5545644288222548097[62] = 0.0;
   out_5545644288222548097[63] = 0.0;
   out_5545644288222548097[64] = 0.0;
   out_5545644288222548097[65] = 0.0;
   out_5545644288222548097[66] = 0.0;
   out_5545644288222548097[67] = 0.0;
   out_5545644288222548097[68] = 0.0;
   out_5545644288222548097[69] = 0.0;
   out_5545644288222548097[70] = 1.0;
   out_5545644288222548097[71] = 0.0;
   out_5545644288222548097[72] = 0.0;
   out_5545644288222548097[73] = 0.0;
   out_5545644288222548097[74] = 0.0;
   out_5545644288222548097[75] = 0.0;
   out_5545644288222548097[76] = 0.0;
   out_5545644288222548097[77] = 0.0;
   out_5545644288222548097[78] = 0.0;
   out_5545644288222548097[79] = 0.0;
   out_5545644288222548097[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_2653294462317607848) {
   out_2653294462317607848[0] = state[0];
   out_2653294462317607848[1] = state[1];
   out_2653294462317607848[2] = state[2];
   out_2653294462317607848[3] = state[3];
   out_2653294462317607848[4] = state[4];
   out_2653294462317607848[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_2653294462317607848[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_2653294462317607848[7] = state[7];
   out_2653294462317607848[8] = state[8];
}
void F_fun(double *state, double dt, double *out_3662456074581171269) {
   out_3662456074581171269[0] = 1;
   out_3662456074581171269[1] = 0;
   out_3662456074581171269[2] = 0;
   out_3662456074581171269[3] = 0;
   out_3662456074581171269[4] = 0;
   out_3662456074581171269[5] = 0;
   out_3662456074581171269[6] = 0;
   out_3662456074581171269[7] = 0;
   out_3662456074581171269[8] = 0;
   out_3662456074581171269[9] = 0;
   out_3662456074581171269[10] = 1;
   out_3662456074581171269[11] = 0;
   out_3662456074581171269[12] = 0;
   out_3662456074581171269[13] = 0;
   out_3662456074581171269[14] = 0;
   out_3662456074581171269[15] = 0;
   out_3662456074581171269[16] = 0;
   out_3662456074581171269[17] = 0;
   out_3662456074581171269[18] = 0;
   out_3662456074581171269[19] = 0;
   out_3662456074581171269[20] = 1;
   out_3662456074581171269[21] = 0;
   out_3662456074581171269[22] = 0;
   out_3662456074581171269[23] = 0;
   out_3662456074581171269[24] = 0;
   out_3662456074581171269[25] = 0;
   out_3662456074581171269[26] = 0;
   out_3662456074581171269[27] = 0;
   out_3662456074581171269[28] = 0;
   out_3662456074581171269[29] = 0;
   out_3662456074581171269[30] = 1;
   out_3662456074581171269[31] = 0;
   out_3662456074581171269[32] = 0;
   out_3662456074581171269[33] = 0;
   out_3662456074581171269[34] = 0;
   out_3662456074581171269[35] = 0;
   out_3662456074581171269[36] = 0;
   out_3662456074581171269[37] = 0;
   out_3662456074581171269[38] = 0;
   out_3662456074581171269[39] = 0;
   out_3662456074581171269[40] = 1;
   out_3662456074581171269[41] = 0;
   out_3662456074581171269[42] = 0;
   out_3662456074581171269[43] = 0;
   out_3662456074581171269[44] = 0;
   out_3662456074581171269[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_3662456074581171269[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_3662456074581171269[47] = -dt*stiffness_front*state[0]/state[1];
   out_3662456074581171269[48] = -dt*stiffness_front*state[0]/state[1];
   out_3662456074581171269[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_3662456074581171269[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_3662456074581171269[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_3662456074581171269[52] = dt*stiffness_front*state[0]/state[1];
   out_3662456074581171269[53] = -9.8100000000000005*dt;
   out_3662456074581171269[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_3662456074581171269[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_3662456074581171269[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_3662456074581171269[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_3662456074581171269[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_3662456074581171269[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_3662456074581171269[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_3662456074581171269[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_3662456074581171269[62] = 0;
   out_3662456074581171269[63] = 0;
   out_3662456074581171269[64] = 0;
   out_3662456074581171269[65] = 0;
   out_3662456074581171269[66] = 0;
   out_3662456074581171269[67] = 0;
   out_3662456074581171269[68] = 0;
   out_3662456074581171269[69] = 0;
   out_3662456074581171269[70] = 1;
   out_3662456074581171269[71] = 0;
   out_3662456074581171269[72] = 0;
   out_3662456074581171269[73] = 0;
   out_3662456074581171269[74] = 0;
   out_3662456074581171269[75] = 0;
   out_3662456074581171269[76] = 0;
   out_3662456074581171269[77] = 0;
   out_3662456074581171269[78] = 0;
   out_3662456074581171269[79] = 0;
   out_3662456074581171269[80] = 1;
}
void h_25(double *state, double *unused, double *out_8588564445688281547) {
   out_8588564445688281547[0] = state[6];
}
void H_25(double *state, double *unused, double *out_3707911559574766282) {
   out_3707911559574766282[0] = 0;
   out_3707911559574766282[1] = 0;
   out_3707911559574766282[2] = 0;
   out_3707911559574766282[3] = 0;
   out_3707911559574766282[4] = 0;
   out_3707911559574766282[5] = 0;
   out_3707911559574766282[6] = 1;
   out_3707911559574766282[7] = 0;
   out_3707911559574766282[8] = 0;
}
void h_24(double *state, double *unused, double *out_1693032786822096014) {
   out_1693032786822096014[0] = state[4];
   out_1693032786822096014[1] = state[5];
}
void H_24(double *state, double *unused, double *out_1535261960569266716) {
   out_1535261960569266716[0] = 0;
   out_1535261960569266716[1] = 0;
   out_1535261960569266716[2] = 0;
   out_1535261960569266716[3] = 0;
   out_1535261960569266716[4] = 1;
   out_1535261960569266716[5] = 0;
   out_1535261960569266716[6] = 0;
   out_1535261960569266716[7] = 0;
   out_1535261960569266716[8] = 0;
   out_1535261960569266716[9] = 0;
   out_1535261960569266716[10] = 0;
   out_1535261960569266716[11] = 0;
   out_1535261960569266716[12] = 0;
   out_1535261960569266716[13] = 0;
   out_1535261960569266716[14] = 1;
   out_1535261960569266716[15] = 0;
   out_1535261960569266716[16] = 0;
   out_1535261960569266716[17] = 0;
}
void h_30(double *state, double *unused, double *out_720462343337418887) {
   out_720462343337418887[0] = state[4];
}
void H_30(double *state, double *unused, double *out_6226244518082014909) {
   out_6226244518082014909[0] = 0;
   out_6226244518082014909[1] = 0;
   out_6226244518082014909[2] = 0;
   out_6226244518082014909[3] = 0;
   out_6226244518082014909[4] = 1;
   out_6226244518082014909[5] = 0;
   out_6226244518082014909[6] = 0;
   out_6226244518082014909[7] = 0;
   out_6226244518082014909[8] = 0;
}
void h_26(double *state, double *unused, double *out_2305028799659192512) {
   out_2305028799659192512[0] = state[7];
}
void H_26(double *state, double *unused, double *out_33591759299289942) {
   out_33591759299289942[0] = 0;
   out_33591759299289942[1] = 0;
   out_33591759299289942[2] = 0;
   out_33591759299289942[3] = 0;
   out_33591759299289942[4] = 0;
   out_33591759299289942[5] = 0;
   out_33591759299289942[6] = 0;
   out_33591759299289942[7] = 1;
   out_33591759299289942[8] = 0;
}
void h_27(double *state, double *unused, double *out_5312716632940824958) {
   out_5312716632940824958[0] = state[3];
}
void H_27(double *state, double *unused, double *out_8449838589265958126) {
   out_8449838589265958126[0] = 0;
   out_8449838589265958126[1] = 0;
   out_8449838589265958126[2] = 0;
   out_8449838589265958126[3] = 1;
   out_8449838589265958126[4] = 0;
   out_8449838589265958126[5] = 0;
   out_8449838589265958126[6] = 0;
   out_8449838589265958126[7] = 0;
   out_8449838589265958126[8] = 0;
}
void h_29(double *state, double *unused, double *out_6363192214418375722) {
   out_6363192214418375722[0] = state[1];
}
void H_29(double *state, double *unused, double *out_6736475862396407093) {
   out_6736475862396407093[0] = 0;
   out_6736475862396407093[1] = 1;
   out_6736475862396407093[2] = 0;
   out_6736475862396407093[3] = 0;
   out_6736475862396407093[4] = 0;
   out_6736475862396407093[5] = 0;
   out_6736475862396407093[6] = 0;
   out_6736475862396407093[7] = 0;
   out_6736475862396407093[8] = 0;
}
void h_28(double *state, double *unused, double *out_311043365279979313) {
   out_311043365279979313[0] = state[0];
}
void H_28(double *state, double *unused, double *out_1654076845326876519) {
   out_1654076845326876519[0] = 1;
   out_1654076845326876519[1] = 0;
   out_1654076845326876519[2] = 0;
   out_1654076845326876519[3] = 0;
   out_1654076845326876519[4] = 0;
   out_1654076845326876519[5] = 0;
   out_1654076845326876519[6] = 0;
   out_1654076845326876519[7] = 0;
   out_1654076845326876519[8] = 0;
}
void h_31(double *state, double *unused, double *out_8863758507972787436) {
   out_8863758507972787436[0] = state[8];
}
void H_31(double *state, double *unused, double *out_3738557521451726710) {
   out_3738557521451726710[0] = 0;
   out_3738557521451726710[1] = 0;
   out_3738557521451726710[2] = 0;
   out_3738557521451726710[3] = 0;
   out_3738557521451726710[4] = 0;
   out_3738557521451726710[5] = 0;
   out_3738557521451726710[6] = 0;
   out_3738557521451726710[7] = 0;
   out_3738557521451726710[8] = 1;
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

void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_25, H_25, NULL, in_z, in_R, in_ea, MAHA_THRESH_25);
}
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<2, 3, 0>(in_x, in_P, h_24, H_24, NULL, in_z, in_R, in_ea, MAHA_THRESH_24);
}
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_30, H_30, NULL, in_z, in_R, in_ea, MAHA_THRESH_30);
}
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_26, H_26, NULL, in_z, in_R, in_ea, MAHA_THRESH_26);
}
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_27, H_27, NULL, in_z, in_R, in_ea, MAHA_THRESH_27);
}
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_29, H_29, NULL, in_z, in_R, in_ea, MAHA_THRESH_29);
}
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_28, H_28, NULL, in_z, in_R, in_ea, MAHA_THRESH_28);
}
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_31, H_31, NULL, in_z, in_R, in_ea, MAHA_THRESH_31);
}
void car_err_fun(double *nom_x, double *delta_x, double *out_4417761323119331107) {
  err_fun(nom_x, delta_x, out_4417761323119331107);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8077599860673998745) {
  inv_err_fun(nom_x, true_x, out_8077599860673998745);
}
void car_H_mod_fun(double *state, double *out_5545644288222548097) {
  H_mod_fun(state, out_5545644288222548097);
}
void car_f_fun(double *state, double dt, double *out_2653294462317607848) {
  f_fun(state,  dt, out_2653294462317607848);
}
void car_F_fun(double *state, double dt, double *out_3662456074581171269) {
  F_fun(state,  dt, out_3662456074581171269);
}
void car_h_25(double *state, double *unused, double *out_8588564445688281547) {
  h_25(state, unused, out_8588564445688281547);
}
void car_H_25(double *state, double *unused, double *out_3707911559574766282) {
  H_25(state, unused, out_3707911559574766282);
}
void car_h_24(double *state, double *unused, double *out_1693032786822096014) {
  h_24(state, unused, out_1693032786822096014);
}
void car_H_24(double *state, double *unused, double *out_1535261960569266716) {
  H_24(state, unused, out_1535261960569266716);
}
void car_h_30(double *state, double *unused, double *out_720462343337418887) {
  h_30(state, unused, out_720462343337418887);
}
void car_H_30(double *state, double *unused, double *out_6226244518082014909) {
  H_30(state, unused, out_6226244518082014909);
}
void car_h_26(double *state, double *unused, double *out_2305028799659192512) {
  h_26(state, unused, out_2305028799659192512);
}
void car_H_26(double *state, double *unused, double *out_33591759299289942) {
  H_26(state, unused, out_33591759299289942);
}
void car_h_27(double *state, double *unused, double *out_5312716632940824958) {
  h_27(state, unused, out_5312716632940824958);
}
void car_H_27(double *state, double *unused, double *out_8449838589265958126) {
  H_27(state, unused, out_8449838589265958126);
}
void car_h_29(double *state, double *unused, double *out_6363192214418375722) {
  h_29(state, unused, out_6363192214418375722);
}
void car_H_29(double *state, double *unused, double *out_6736475862396407093) {
  H_29(state, unused, out_6736475862396407093);
}
void car_h_28(double *state, double *unused, double *out_311043365279979313) {
  h_28(state, unused, out_311043365279979313);
}
void car_H_28(double *state, double *unused, double *out_1654076845326876519) {
  H_28(state, unused, out_1654076845326876519);
}
void car_h_31(double *state, double *unused, double *out_8863758507972787436) {
  h_31(state, unused, out_8863758507972787436);
}
void car_H_31(double *state, double *unused, double *out_3738557521451726710) {
  H_31(state, unused, out_3738557521451726710);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
void car_set_rotational_inertia(double x) {
  set_rotational_inertia(x);
}
void car_set_center_to_front(double x) {
  set_center_to_front(x);
}
void car_set_center_to_rear(double x) {
  set_center_to_rear(x);
}
void car_set_stiffness_front(double x) {
  set_stiffness_front(x);
}
void car_set_stiffness_rear(double x) {
  set_stiffness_rear(x);
}
}

const EKF car = {
  .name = "car",
  .kinds = { 25, 24, 30, 26, 27, 29, 28, 31 },
  .feature_kinds = {  },
  .f_fun = car_f_fun,
  .F_fun = car_F_fun,
  .err_fun = car_err_fun,
  .inv_err_fun = car_inv_err_fun,
  .H_mod_fun = car_H_mod_fun,
  .predict = car_predict,
  .hs = {
    { 25, car_h_25 },
    { 24, car_h_24 },
    { 30, car_h_30 },
    { 26, car_h_26 },
    { 27, car_h_27 },
    { 29, car_h_29 },
    { 28, car_h_28 },
    { 31, car_h_31 },
  },
  .Hs = {
    { 25, car_H_25 },
    { 24, car_H_24 },
    { 30, car_H_30 },
    { 26, car_H_26 },
    { 27, car_H_27 },
    { 29, car_H_29 },
    { 28, car_H_28 },
    { 31, car_H_31 },
  },
  .updates = {
    { 25, car_update_25 },
    { 24, car_update_24 },
    { 30, car_update_30 },
    { 26, car_update_26 },
    { 27, car_update_27 },
    { 29, car_update_29 },
    { 28, car_update_28 },
    { 31, car_update_31 },
  },
  .Hes = {
  },
  .sets = {
    { "rotational_inertia", car_set_rotational_inertia },
    { "center_to_front", car_set_center_to_front },
    { "center_to_rear", car_set_center_to_rear },
    { "stiffness_front", car_set_stiffness_front },
    { "stiffness_rear", car_set_stiffness_rear },
  },
  .extra_routines = {
  },
};

ekf_lib_init(car)
