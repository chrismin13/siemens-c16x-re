// diag_ae_cyl_outputs @ 0b92b0  (288 bytes)

/* Tester $AE injector controls. CPID 12 (masks 1, 2, 4, 8) holds chosen injectors open or shut
   (C900, FD86.5) and needs factory test mode, so it is refused on this car. CPID A0 is the injector
   click test: each chosen injector opens 20 ms every 100 ms with the engine stopped (0db4aa) and
   sprays petrol if there is fuel pressure. NRC 22 while the other one runs. A0 ends by AE 00, 5 s
   without the tester or the engine turning. The mask follows the firing order: 1 = cylinder 1, 2 =
   cylinder 3, 4 = cylinder 4, 8 = cylinder 2 (the same injector numbers have their faults reported
   as P0201, P0203, P0204, P0202: 0da74a). Stores nothing */

void diag_ae_cyl_outputs(void)

{
  if (DAT_00c737 == -0x60) {
    if ((DAT_00fd86 & 0x20) == 0) {
      diag_devctl_inj_test();
      return;
    }
  }
  else if ((v_eng_fc_flags & 0x1000) == 0) {
    if (DAT_00c736 != '\a') {
      if (DAT_00c736 != '\0') {
        v_diag_nrc = 0x31;
        diag_devctl_stop_all();
        return;
      }
      DAT_00d34a = DAT_00d34a & ~DAT_00d0f6;
      DAT_00d34c = DAT_00d34c & ~DAT_00d0f8;
      DAT_00c900 = 0;
      DAT_00fd86 = DAT_00fd86 & 0xffdf;
      inj_hw_off();
      inj_hw_init();
      return;
    }
    DAT_00d34a = DAT_00d34a | DAT_00d0f6;
    DAT_00d34c = DAT_00d34c | DAT_00d0f8;
    if (DAT_00c73a == -1) {
      DAT_00d34e = DAT_00d34e | DAT_00d0f6;
      DAT_00d350 = DAT_00d350 | DAT_00d0f8;
      DAT_00c900 = DAT_00c900 | DAT_00c738;
      inj_hw_off();
      sys_trapvec_68();
      DAT_00fd86 = DAT_00fd86 | 0x20;
    }
    else if (DAT_00c73a == '\0') {
      DAT_00d34e = DAT_00d34e & ~DAT_00d0f6;
      DAT_00d350 = DAT_00d350 & ~DAT_00d0f8;
      DAT_00c900 = DAT_00c900 & ~DAT_00c738;
    }
    else {
      v_diag_nrc = 0x31;
      diag_devctl_stop_all();
    }
    if ((DAT_00fd86 & 0x20) == 0) {
      return;
    }
    if ((DAT_00c900 & 1) == 0) {
      inj_force_closed(0);
    }
    else {
      inj_force_open(0);
    }
    if ((DAT_00c900 & 2) == 0) {
      inj_force_closed(1);
    }
    else {
      inj_force_open(1);
    }
    if ((DAT_00c900 & 4) == 0) {
      inj_force_closed(2);
    }
    else {
      inj_force_open(2);
    }
    if ((DAT_00c900 & 8) == 0) {
      inj_force_closed(3);
      return;
    }
    inj_force_open(3);
    return;
  }
  v_diag_nrc = 0x22;
  return;
}


/* ---- disassembly ----
0b92b0  movb RL1,0xc737
0b92b4  cmpb RL1,#0xa0
0b92b8  jmpr cc_NE,0x0b92c8
0b92ba  jnb 0xfd86.0x5,0x0b92c2
0b92be  jmpa cc_UC,0x0b93c6
0b92c2  LAB_0b92c2: calls 0x0db4aa
0b92c6  rets
0b92c8  LAB_0b92c8: jnb 0xfd80.0xc,0x0b92d0
0b92cc  jmpa cc_UC,0x0b93c6
0b92d0  LAB_0b92d0: mov r12,0xd0f6
0b92d4  mov r13,0xd0f8
0b92d8  movb RL1,0xc736
0b92dc  cmpb RL1,#0x7
0b92de  jmpa cc_NE,0x0b9396
0b92e2  or 0xd34a,r12
0b92e6  or 0xd34c,r13
0b92ea  movb RL2,0xc73a
0b92ee  cmpb RL2,#0xff
0b92f2  jmpr cc_NE,0x0b930e
0b92f4  or 0xd34e,r12
0b92f8  or 0xd350,r13
0b92fc  movb RL3,0xc738
0b9300  orb 0xc900,RL3
0b9304  calls 0x095f7e
0b9308  trap #0x0001a0
0b930a  bset 0xfd86.0x5
0b930c  jmpr cc_UC,0x0b9338
0b930e  LAB_0b930e: movb RL1,0xc73a
0b9312  jmpr cc_NE,0x0b932c
0b9314  cpl r12
0b9316  cpl r13
0b9318  and 0xd34e,r12
0b931c  and 0xd350,r13
0b9320  movb RL2,0xc738
0b9324  cplb RL2
0b9326  andb 0xc900,RL2
0b932a  jmpr cc_UC,0x0b9338
0b932c  LAB_0b932c: movb RL1,#0x31
0b9330  movb 0xf435,RL1
0b9334  calls 0x0b908a
0b9338  LAB_0b9338: jnb 0xfd86.0x5,0x0b93ce
0b933c  movb RL1,0xc900
0b9340  jnb r1.0x0,0x0b934c
0b9344  mov r12,#0x0
0b9346  calls 0x0961e6
0b934a  jmpr cc_UC,0x0b9352
0b934c  LAB_0b934c: mov r12,#0x0
0b934e  calls 0x096182
0b9352  LAB_0b9352: movb RL1,0xc900
0b9356  jnb r1.0x1,0x0b9362
0b935a  mov r12,#0x1
0b935c  calls 0x0961e6
0b9360  jmpr cc_UC,0x0b9368
0b9362  LAB_0b9362: mov r12,#0x1
0b9364  calls 0x096182
0b9368  LAB_0b9368: movb RL1,0xc900
0b936c  jnb r1.0x2,0x0b9378
0b9370  mov r12,#0x2
0b9372  calls 0x0961e6
0b9376  jmpr cc_UC,0x0b937e
0b9378  LAB_0b9378: mov r12,#0x2
0b937a  calls 0x096182
0b937e  LAB_0b937e: movb RL1,0xc900
0b9382  jnb r1.0x3,0x0b938e
0b9386  mov r12,#0x3
0b9388  calls 0x0961e6
0b938c  rets
0b938e  LAB_0b938e: mov r12,#0x3
0b9390  calls 0x096182
0b9394  rets
0b9396  LAB_0b9396: movb RL1,0xc736
0b939a  jmpr cc_NE,0x0b93b8
0b939c  cpl r12
0b939e  cpl r13
0b93a0  and 0xd34a,r12
0b93a4  and 0xd34c,r13
0b93a8  movb 0xc900,0xff1c
0b93ac  bclr 0xfd86.0x5
0b93ae  calls 0x095f7e
0b93b2  calls 0x095eda
0b93b6  rets
0b93b8  LAB_0b93b8: movb RL1,#0x31
0b93bc  movb 0xf435,RL1
0b93c0  calls 0x0b908a
0b93c4  rets
0b93c6  LAB_0b93c6: movb RL1,#0x22
0b93ca  movb 0xf435,RL1
0b93ce  LAB_0b93ce: rets
*/
