// evap_ctrl_state_machine @ 0ab854  (574 bytes)

/* Tank purge sequence, every 100 ms (0ab83c, jump table 90af8). 0xD01E: 0 start, 1 valve closed and
   waiting, 2 small test purge, 3 opening step by step while the canister load is estimated, 4
   normal purge (vapour limit divided by the load), 5 closing for a pause, 6 closing after an abort.
   It follows the request bits FD26.9 to .15 made by 0ac448 (.9 fuel trim out of range, .10 blocked,
   .11 inhibited, .12 test purge only, .13 load estimate allowed, .14 normal purge, .15 go on after
   the pause); 0xD020 says how a state was entered, 0xD022 where to resume */

void evap_ctrl_state_machine(void)

{
  byte bVar1;
  ushort uVar2;
  
  uVar2 = v_evap_flags;
  bVar1 = (byte)(v_evap_flags >> 8);
  switch(v_evap_state) {
  case 0:
    DAT_00d022 = 0;
    DAT_00d036 = 0;
    break;
  case 1:
    if (((v_evap_flags & 0x800) == 0) && (!(bool)((bVar1 & 2) >> 1 | (bVar1 & 4) >> 2))) {
      if ((v_evap_flags & 0x1000) != 0) {
        v_evap_state = 2;
        v_evap_substate = 1;
        return;
      }
      if (((v_evap_flags & 0x4000) == 0) && (DAT_00d022 != 1)) {
        evap_ctrl_reset();
        v_evap_state = 3;
        v_evap_substate = 0;
        return;
      }
      DAT_00d022 = 0;
      return;
    }
    if ((v_evap_flags & 0x800) != 0) {
      return;
    }
    goto LAB_0ab8d8;
  case 2:
    if ((v_evap_flags & 0x1000) != 0) {
      return;
    }
    if (((v_evap_flags & 0x800) == 0) && (!(bool)((bVar1 & 2) >> 1 | (bVar1 & 4) >> 2))) {
      if ((v_evap_flags & 0x4000) != 0) {
        DAT_00d022 = 0;
        return;
      }
      if (DAT_00d022 == 1) {
        DAT_00d022 = 0;
        return;
      }
      v_evap_state = 6;
      v_evap_substate = 0xb;
      return;
    }
    v_evap_state = 1;
    if ((v_evap_flags & 0x800) != 0) {
      v_evap_substate = 2;
      return;
    }
LAB_0ab8d8:
    v_evap_substate = 0;
    if ((v_evap_flags & 0x200) == 0) {
      v_evap_substate = 0;
      return;
    }
    DAT_00d036 = 0;
    DAT_00d022 = 0;
    return;
  case 3:
    if ((v_evap_flags & 0x2000) != 0) {
      if (v_evap_phase != 3) {
        return;
      }
      DAT_00c1e3 = 0;
      DAT_00c1e4 = 0;
      v_evap_flags = v_evap_flags & 0xffbe | 10;
      DAT_00d04a = v_lam_stft;
      v_evap_state = 5;
      v_evap_substate = 9;
      return;
    }
    DAT_00c1e3 = 0;
    if ((v_evap_flags & 0x4000) == 0) {
      v_evap_flags = v_evap_flags & 0xffbe;
      DAT_00c1e4 = 0;
      if ((uVar2 & 0x200) == 0) {
        if ((uVar2 & 0x1000) == 0) {
          v_evap_state = 1;
          if ((uVar2 & 0x400) == 0) {
            v_evap_substate = 3;
          }
          else {
            v_evap_substate = 0;
          }
        }
        else {
          v_evap_state = 2;
          v_evap_substate = 4;
        }
        DAT_00d022 = 1;
        return;
      }
      goto LAB_0ab9b6;
    }
    DAT_00d030 = 0;
    DAT_00d048 = 0;
    DAT_00d034 = 0;
    DAT_00d04a = v_lam_stft;
    v_evap_state = 4;
    v_evap_flags = v_evap_flags & 0xfffe;
    break;
  case 4:
    if (((v_evap_flags & 0x4000) != 0) && (v_evap_phase != 3)) {
      return;
    }
    if ((v_evap_flags & 0x200) == 0) {
      if (v_evap_ratio_lim < v_evap_purge_ratio) {
        v_evap_purge_ratio = v_evap_ratio_lim;
      }
      if (v_evap_phase != 3) {
        if ((v_evap_flags & 0x1000) == 0) {
          v_evap_state = 1;
          if ((v_evap_flags & 0x400) == 0) {
            v_evap_substate = 5;
          }
          else {
            v_evap_substate = 0;
          }
        }
        else {
          v_evap_state = 2;
          v_evap_substate = 6;
        }
        DAT_00d022 = 2;
        return;
      }
      v_evap_flags = v_evap_flags | 0x18;
      DAT_00d02c = v_evap_can_load;
      DAT_00c1e3 = 0;
      v_evap_state = 5;
      v_evap_substate = 10;
      return;
    }
LAB_0ab9b6:
    v_evap_state = 1;
    v_evap_substate = 0;
    v_evap_flags = v_evap_flags & 0xfffd;
    return;
  case 5:
    if ((v_evap_flags & 0x8000) != 0) {
      return;
    }
    if ((v_evap_flags & 0x1000) != 0) {
      v_evap_state = 2;
      v_evap_substate = 8;
      return;
    }
    v_evap_state = 1;
    if ((v_evap_flags & 0x800) != 0) {
      v_evap_substate = 7;
      return;
    }
    break;
  case 6:
    if ((v_evap_flags & 0x20) != 0) {
      return;
    }
    if ((v_evap_flags & 0x2000) != 0) {
      v_evap_state = 3;
      v_evap_substate = 0;
      evap_ctrl_reset();
      return;
    }
    if ((v_evap_flags & 0x1000) != 0) {
      v_evap_state = 2;
      v_evap_substate = 0xc;
      return;
    }
    v_evap_state = 1;
    break;
  default:
    v_evap_state = 1;
    return;
  }
  v_evap_substate = 0;
  return;
}


/* ---- disassembly ----
0ab854  mov r12,0xd01e
0ab858  cmp r12,#0x6
0ab85a  default: jmpa cc_UGT,0x0aba8a
0ab85e  shl r12,#0x1
0ab860  add r12,#0x8af8
0ab864  mov r12,[r12]
0ab866  switchD: jmpi cc_UC,[r12]
0ab868  caseD_0: mov 0xd022,0xff1c
0ab86c  mov 0xd036,0xff1c
0ab870  jmpa cc_UC,0x0aba84
0ab874  caseD_1: jb 0xfd26.0xb,0x0ab87e
0ab878  bcmp 0xfd26.0x9,0xfd26.0xa
0ab87c  jmpr cc_NV,0x0ab888
0ab87e  LAB_0ab87e: jnb 0xfd26.0xb,0x0ab886
0ab882  jmpa cc_UC,0x0aba90
0ab886  LAB_0ab886: jmpr cc_UC,0x0ab8d8
0ab888  LAB_0ab888: jnb 0xfd26.0xc,0x0ab89a
0ab88c  mov r12,#0x2
0ab88e  mov 0xd01e,r12
0ab892  mov r13,#0x1
0ab894  mov 0xd020,r13
0ab898  rets
0ab89a  LAB_0ab89a: jb 0xfd26.0xe,0x0ab8fa
0ab89e  mov r12,0xd022
0ab8a2  cmp r12,#0x1
0ab8a4  jmpr cc_EQ,0x0ab8fa
0ab8a6  calls 0x0ac250
0ab8aa  mov r12,#0x3
0ab8ac  mov 0xd01e,r12
0ab8b0  jmpa cc_UC,0x0aba84
0ab8b4  caseD_2: jnb 0xfd26.0xc,0x0ab8bc
0ab8b8  jmpa cc_UC,0x0aba90
0ab8bc  LAB_0ab8bc: jb 0xfd26.0xb,0x0ab8c6
0ab8c0  bcmp 0xfd26.0x9,0xfd26.0xa
0ab8c4  jmpr cc_NV,0x0ab8ee
0ab8c6  LAB_0ab8c6: mov r12,#0x1
0ab8c8  mov 0xd01e,r12
0ab8cc  jnb 0xfd26.0xb,0x0ab8d8
0ab8d0  mov r13,#0x2
0ab8d2  mov 0xd020,r13
0ab8d6  rets
0ab8d8  LAB_0ab8d8: mov 0xd020,0xff1c
0ab8dc  jb 0xfd26.0x9,0x0ab8e4
0ab8e0  jmpa cc_UC,0x0aba90
0ab8e4  LAB_0ab8e4: mov 0xd036,0xff1c
0ab8e8  mov 0xd022,0xff1c
0ab8ec  rets
0ab8ee  LAB_0ab8ee: jb 0xfd26.0xe,0x0ab8fa
0ab8f2  mov r12,0xd022
0ab8f6  cmp r12,#0x1
0ab8f8  jmpr cc_NE,0x0ab900
0ab8fa  LAB_0ab8fa: mov 0xd022,0xff1c
0ab8fe  rets
0ab900  LAB_0ab900: mov r12,#0x6
0ab902  mov 0xd01e,r12
0ab906  mov r13,#0xb
0ab908  mov 0xd020,r13
0ab90c  rets
0ab90e  caseD_3: jnb 0xfd26.0xd,0x0ab942
0ab912  mov r12,0xd05e
0ab916  cmp r12,#0x3
0ab918  jmpa cc_NE,0x0aba90
0ab91c  movb 0xc1e3,0xff1c
0ab920  bclr 0xfd26.0x0
0ab922  bclr 0xfd26.0x6
0ab924  movb 0xc1e4,0xff1c
0ab928  bset 0xfd26.0x1
0ab92a  bset 0xfd26.0x3
0ab92c  mov r13,0xf464
0ab930  mov 0xd04a,r13
0ab934  mov r14,#0x5
0ab936  mov 0xd01e,r14
0ab93a  mov r15,#0x9
0ab93c  mov 0xd020,r15
0ab940  rets
0ab942  LAB_0ab942: bclr 0xfd26.0x0
0ab944  movb 0xc1e3,0xff1c
0ab948  jnb 0xfd26.0xe,0x0ab96a
0ab94c  mov 0xd030,0xff1c
0ab950  mov 0xd048,0xff1c
0ab954  mov 0xd034,0xff1c
0ab958  mov r12,0xf464
0ab95c  mov 0xd04a,r12
0ab960  mov r13,#0x4
0ab962  mov 0xd01e,r13
0ab966  jmpa cc_UC,0x0aba84
0ab96a  LAB_0ab96a: bclr 0xfd26.0x6
0ab96c  movb 0xc1e4,0xff1c
0ab970  jb 0xfd26.0x9,0x0ab9b6
0ab974  jnb 0xfd26.0xc,0x0ab986
0ab978  mov r12,#0x2
0ab97a  mov 0xd01e,r12
0ab97e  mov r13,#0x4
0ab980  mov 0xd020,r13
0ab984  jmpr cc_UC,0x0ab99c
0ab986  LAB_0ab986: mov r12,#0x1
0ab988  mov 0xd01e,r12
0ab98c  jnb 0xfd26.0xa,0x0ab996
0ab990  mov 0xd020,0xff1c
0ab994  jmpr cc_UC,0x0ab99c
0ab996  LAB_0ab996: mov r12,#0x3
0ab998  mov 0xd020,r12
0ab99c  LAB_0ab99c: mov r12,#0x1
0ab99e  mov 0xd022,r12
0ab9a2  rets
0ab9a4  caseD_4: jnb 0xfd26.0xe,0x0ab9b2
0ab9a8  mov r12,0xd05e
0ab9ac  cmp r12,#0x3
0ab9ae  jmpa cc_NE,0x0aba90
0ab9b2  LAB_0ab9b2: jnb 0xfd26.0x9,0x0ab9c4
0ab9b6  LAB_0ab9b6: mov r12,#0x1
0ab9b8  mov 0xd01e,r12
0ab9bc  mov 0xd020,0xff1c
0ab9c0  bclr 0xfd26.0x1
0ab9c2  rets
0ab9c4  LAB_0ab9c4: mov r12,0xd026
0ab9c8  cmp r12,0xd066
0ab9cc  jmpr cc_ULE,0x0ab9d6
0ab9ce  mov r13,0xd066
0ab9d2  mov 0xd026,r13
0ab9d6  LAB_0ab9d6: mov r12,0xd05e
0ab9da  cmp r12,#0x3
0ab9dc  jmpr cc_NE,0x0ab9fc
0ab9de  bset 0xfd26.0x3
0ab9e0  bset 0xfd26.0x4
0ab9e2  mov r13,0xd02a
0ab9e6  mov 0xd02c,r13
0ab9ea  movb 0xc1e3,0xff1c
0ab9ee  mov r14,#0x5
0ab9f0  mov 0xd01e,r14
0ab9f4  mov r15,#0xa
0ab9f6  mov 0xd020,r15
0ab9fa  rets
0ab9fc  LAB_0ab9fc: jnb 0xfd26.0xc,0x0aba0e
0aba00  mov r12,#0x2
0aba02  mov 0xd01e,r12
0aba06  mov r13,#0x6
0aba08  mov 0xd020,r13
0aba0c  jmpr cc_UC,0x0aba24
0aba0e  LAB_0aba0e: mov r12,#0x1
0aba10  mov 0xd01e,r12
0aba14  jnb 0xfd26.0xa,0x0aba1e
0aba18  mov 0xd020,0xff1c
0aba1c  caseD_5f: jmpr cc_UC,0x0aba24
0aba1e  LAB_0aba1e: mov r12,#0x5
0aba20  mov 0xd020,r12
0aba24  LAB_0aba24: mov r12,#0x2
0aba26  mov 0xd022,r12
0aba2a  rets
0aba2c  caseD_5: jb 0xfd26.0xf,0x0aba90
0aba30  jnb 0xfd26.0xc,0x0aba42
0aba34  mov r12,#0x2
0aba36  mov 0xd01e,r12
0aba3a  mov r13,#0x8
0aba3c  mov 0xd020,r13
0aba40  rets
0aba42  LAB_0aba42: mov r12,#0x1
0aba44  mov 0xd01e,r12
0aba48  jnb 0xfd26.0xb,0x0aba84
0aba4c  mov r13,#0x7
0aba4e  mov 0xd020,r13
0aba52  rets
0aba54  caseD_6: jb 0xfd26.0x5,0x0aba90
0aba58  jnb 0xfd26.0xd,0x0aba6c
0aba5c  mov r12,#0x3
0aba5e  mov 0xd01e,r12
0aba62  mov 0xd020,0xff1c
0aba66  calls 0x0ac250
0aba6a  rets
0aba6c  LAB_0aba6c: jnb 0xfd26.0xc,0x0aba7e
0aba70  mov r12,#0x2
0aba72  mov 0xd01e,r12
0aba76  mov r13,#0xc
0aba78  mov 0xd020,r13
0aba7c  rets
0aba7e  LAB_0aba7e: mov r12,#0x1
0aba80  mov 0xd01e,r12
0aba84  LAB_0aba84: mov 0xd020,0xff1c
0aba88  rets
0aba8a  LAB_0aba8a: mov r12,#0x1
0aba8c  mov 0xd01e,r12
0aba90  LAB_0aba90: rets
*/
