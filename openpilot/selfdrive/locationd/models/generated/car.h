#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_4417761323119331107);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8077599860673998745);
void car_H_mod_fun(double *state, double *out_5545644288222548097);
void car_f_fun(double *state, double dt, double *out_2653294462317607848);
void car_F_fun(double *state, double dt, double *out_3662456074581171269);
void car_h_25(double *state, double *unused, double *out_8588564445688281547);
void car_H_25(double *state, double *unused, double *out_3707911559574766282);
void car_h_24(double *state, double *unused, double *out_1693032786822096014);
void car_H_24(double *state, double *unused, double *out_1535261960569266716);
void car_h_30(double *state, double *unused, double *out_720462343337418887);
void car_H_30(double *state, double *unused, double *out_6226244518082014909);
void car_h_26(double *state, double *unused, double *out_2305028799659192512);
void car_H_26(double *state, double *unused, double *out_33591759299289942);
void car_h_27(double *state, double *unused, double *out_5312716632940824958);
void car_H_27(double *state, double *unused, double *out_8449838589265958126);
void car_h_29(double *state, double *unused, double *out_6363192214418375722);
void car_H_29(double *state, double *unused, double *out_6736475862396407093);
void car_h_28(double *state, double *unused, double *out_311043365279979313);
void car_H_28(double *state, double *unused, double *out_1654076845326876519);
void car_h_31(double *state, double *unused, double *out_8863758507972787436);
void car_H_31(double *state, double *unused, double *out_3738557521451726710);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}