#ifndef LIBCDVD_INTERNAL_H
#define LIBCDVD_INTERNAL_H

#include <libcdvd.h>
#include <sifrpc.h>

extern int SCE_CD_debug;
extern int _sceCd_Read_cur_pos[];
extern int _sceCd_c_cb_sem;
extern sceSifRpcClientData _sceCd_cd_ncmd;
extern sceSifRpcClientData _sceCd_cd_scmd;
extern volatile int _sceCd_ee_read_mode;
extern int _sceCd_ncmd_semid;
extern int _sceCd_ncmdrdata[];
extern int _sceCd_ncmdsdata[];
extern int _sceCd_rd_intr_data[];
extern int _sceCd_scmd_semid;
extern int _sceCd_scmdrdata[];
extern volatile int sceCdCbfunc_num;

void CB_DelayTh(int id, unsigned short time, void *arg);
int PowerOffCB(void);
void _Cdvd_cbLoop(void *arg);
void _sceCd_cd_callback(void *data);
void _sceCd_cd_read_intr(void *pkt);
int _sceCd_ncmd_prechk(int cmd);
int _sceCd_scmd_prechk(int cmd);
void cdvd_exit(void);
void cmd_sem_init(void);
#endif
