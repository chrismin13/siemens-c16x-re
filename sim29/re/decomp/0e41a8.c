// can_api_init @ 0e41a8  (14 bytes)

/* CAN1 (0xEF00, Ford HS-CAN) boot init: sets message layer 0xFB3C, ISO-TP layer 0xFA9E, and
   controller driver 0xF9F2 states to 0 (S75 0981a4) */

void can_api_init(void)

{
  v_can_api_state = 0;
  v_can_tp_layer_st = 0;
  v_can_drv_state = 0;
  return;
}


/* ---- disassembly ----
0e41a8  mov 0xfb3c,0xff1c
0e41ac  mov 0xfa9e,0xff1c
0e41b0  mov 0xf9f2,0xff1c
0e41b4  rets
*/
