#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_7087824784600656342);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_2804614215594747713);
void pose_H_mod_fun(double *state, double *out_7541066455319501852);
void pose_f_fun(double *state, double dt, double *out_5412902972538722057);
void pose_F_fun(double *state, double dt, double *out_4135490942282326878);
void pose_h_4(double *state, double *unused, double *out_8116190012950113738);
void pose_H_4(double *state, double *unused, double *out_6343118973436603748);
void pose_h_10(double *state, double *unused, double *out_6469060532331639539);
void pose_H_10(double *state, double *unused, double *out_169567782203585139);
void pose_h_13(double *state, double *unused, double *out_6660954372923064686);
void pose_H_13(double *state, double *unused, double *out_8269869636970423844);
void pose_h_14(double *state, double *unused, double *out_8062209303900826705);
void pose_H_14(double *state, double *unused, double *out_9020836667977575572);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}