#include "Emm_V5.h"

/**
  * @brief    ½«µ±Ç°Î»ÖÃÇåÁã
  * @param    addr  £ºµç»úµØÖ·
  * @retval   µØÖ· + ¹¦ÄÜÂë + ÃüÁî×´Ì¬ + Ğ£Ñé×Ö½Ú
  */
void Emm_V5_Reset_CurPos_To_Zero(uint8_t addr)
{
  uint8_t cmd[16] = {0};
  
  // ×°ÔØÃüÁî
  cmd[0] =  addr;                       // µØÖ·
  cmd[1] =  0x0A;                       // ¹¦ÄÜÂë
  cmd[2] =  0x6D;                       // ¸¨ÖúÂë
  cmd[3] =  0x6B;                       // Ğ£Ñé×Ö½Ú
  
  // ·¢ËÍÃüÁî
  usart_SendCmd(cmd, 4);
}

/**
  * @brief    ½â³ı¶Â×ª±£»¤
  * @param    addr  £ºµç»úµØÖ·
  * @retval   µØÖ· + ¹¦ÄÜÂë + ÃüÁî×´Ì¬ + Ğ£Ñé×Ö½Ú
  */
void Emm_V5_Reset_Clog_Pro(uint8_t addr)
{
  uint8_t cmd[16] = {0};
  
  // ×°ÔØÃüÁî
  cmd[0] =  addr;                       // µØÖ·
  cmd[1] =  0x0E;                       // ¹¦ÄÜÂë
  cmd[2] =  0x52;                       // ¸¨ÖúÂë
  cmd[3] =  0x6B;                       // Ğ£Ñé×Ö½Ú
  
  // ·¢ËÍÃüÁî
  usart_SendCmd(cmd, 4);
}

/**
  * @brief    ¶ÁÈ¡ÏµÍ³²ÎÊı
  * @param    addr  £ºµç»úµØÖ·
  * @param    s     £ºÏµÍ³²ÎÊıÀàĞÍ
  * @retval   µØÖ· + ¹¦ÄÜÂë + ÃüÁî×´Ì¬ + Ğ£Ñé×Ö½Ú
  */
void Emm_V5_Read_Sys_Params(uint8_t addr, SysParams_t s)
{
  uint8_t i = 0;
  uint8_t cmd[16] = {0};
  
  // ×°ÔØÃüÁî
  cmd[i] = addr; ++i;                   // µØÖ·

  switch(s)                             // ¹¦ÄÜÂë
  {
    case S_VER  : cmd[i] = 0x1F; ++i; break;
    case S_RL   : cmd[i] = 0x20; ++i; break;
    case S_PID  : cmd[i] = 0x21; ++i; break;
    case S_VBUS : cmd[i] = 0x24; ++i; break;
    case S_CPHA : cmd[i] = 0x27; ++i; break;
    case S_ENCL : cmd[i] = 0x31; ++i; break;
    case S_TPOS : cmd[i] = 0x33; ++i; break;
    case S_VEL  : cmd[i] = 0x35; ++i; break;
    case S_CPOS : cmd[i] = 0x36; ++i; break;
    case S_PERR : cmd[i] = 0x37; ++i; break;
    case S_FLAG : cmd[i] = 0x3A; ++i; break;
    case S_ORG  : cmd[i] = 0x3B; ++i; break;
    case S_Conf : cmd[i] = 0x42; ++i; cmd[i] = 0x6C; ++i; break;
    case S_State: cmd[i] = 0x43; ++i; cmd[i] = 0x7A; ++i; break;
    default: break;
  }

  cmd[i] = 0x6B; ++i;                   // Ğ£Ñé×Ö½Ú
  
  // ·¢ËÍÃüÁî
  usart_SendCmd(cmd, i);
}

/**
  * @brief    ĞŞ¸Ä¿ª»·/±Õ»·¿ØÖÆÄ£Ê½
  * @param    addr     £ºµç»úµØÖ·
  * @param    svF      £ºÊÇ·ñ´æ´¢±êÖ¾£¬falseÎª²»´æ´¢£¬trueÎª´æ´¢
  * @param    ctrl_mode£º¿ØÖÆÄ£Ê½£¨¶ÔÓ¦ÆÁÄ»ÉÏµÄP_Pul²Ëµ¥£©£¬0ÊÇ¹Ø±ÕÂö³åÊäÈëÒı½Å£¬1ÊÇ¿ª»·Ä£Ê½£¬2ÊÇ±Õ»·Ä£Ê½£¬3ÊÇÈÃEn¶Ë¿Ú¸´ÓÃÎª¶àÈ¦ÏŞÎ»¿ª¹ØÊäÈëÒı½Å£¬Dir¶Ë¿Ú¸´ÓÃÎªµ½Î»Êä³ö¸ßµçÆ½¹¦ÄÜ
  * @retval   µØÖ· + ¹¦ÄÜÂë + ÃüÁî×´Ì¬ + Ğ£Ñé×Ö½Ú
  */
void Emm_V5_Modify_Ctrl_Mode(uint8_t addr, bool svF, uint8_t ctrl_mode)
{
  uint8_t cmd[16] = {0};
  
  // ×°ÔØÃüÁî
  cmd[0] =  addr;                       // µØÖ·
  cmd[1] =  0x46;                       // ¹¦ÄÜÂë
  cmd[2] =  0x69;                       // ¸¨ÖúÂë
  cmd[3] =  svF;                        // ÊÇ·ñ´æ´¢±êÖ¾£¬falseÎª²»´æ´¢£¬trueÎª´æ´¢
  cmd[4] =  ctrl_mode;                  // ¿ØÖÆÄ£Ê½£¨¶ÔÓ¦ÆÁÄ»ÉÏµÄP_Pul²Ëµ¥£©£¬0ÊÇ¹Ø±ÕÂö³åÊäÈëÒı½Å£¬1ÊÇ¿ª»·Ä£Ê½£¬2ÊÇ±Õ»·Ä£Ê½£¬3ÊÇÈÃEn¶Ë¿Ú¸´ÓÃÎª¶àÈ¦ÏŞÎ»¿ª¹ØÊäÈëÒı½Å£¬Dir¶Ë¿Ú¸´ÓÃÎªµ½Î»Êä³ö¸ßµçÆ½¹¦ÄÜ
  cmd[5] =  0x6B;                       // Ğ£Ñé×Ö½Ú
  
  // ·¢ËÍÃüÁî
  usart_SendCmd(cmd, 6);
}

/**
  * @brief    Ê¹ÄÜĞÅºÅ¿ØÖÆ
  * @param    addr  £ºµç»úµØÖ·
  * @param    state £ºÊ¹ÄÜ×´Ì¬     £¬trueÎªÊ¹ÄÜµç»ú£¬falseÎª¹Ø±Õµç»ú
  * @param    snF   £º¶à»úÍ¬²½±êÖ¾ £¬falseÎª²»ÆôÓÃ£¬trueÎªÆôÓÃ
  * @retval   µØÖ· + ¹¦ÄÜÂë + ÃüÁî×´Ì¬ + Ğ£Ñé×Ö½Ú
  */
void Emm_V5_En_Control(uint8_t addr, bool state, bool snF)
{
  uint8_t cmd[16] = {0};
  
  // ×°ÔØÃüÁî
  cmd[0] =  addr;                       // µØÖ·
  cmd[1] =  0xF3;                       // ¹¦ÄÜÂë
  cmd[2] =  0xAB;                       // ¸¨ÖúÂë
  cmd[3] =  (uint8_t)state;             // Ê¹ÄÜ×´Ì¬
  cmd[4] =  snF;                        // ¶à»úÍ¬²½ÔË¶¯±êÖ¾
  cmd[5] =  0x6B;                       // Ğ£Ñé×Ö½Ú
  
  // ·¢ËÍÃüÁî
  usart_SendCmd(cmd, 6);
}

/**
  * @brief    ËÙ¶ÈÄ£Ê½
  * @param    addr£ºµç»úµØÖ·
  * @param    dir £º·½Ïò       £¬0ÎªCW£¬ÆäÓàÖµÎªCCW
  * @param    vel £ºËÙ¶È       £¬·¶Î§0 - 5000RPM
  * @param    acc £º¼ÓËÙ¶È     £¬·¶Î§0 - 255£¬×¢Òâ£º0ÊÇÖ±½ÓÆô¶¯
  * @param    snF £º¶à»úÍ¬²½±êÖ¾£¬falseÎª²»ÆôÓÃ£¬trueÎªÆôÓÃ
  * @retval   µØÖ· + ¹¦ÄÜÂë + ÃüÁî×´Ì¬ + Ğ£Ñé×Ö½Ú
  */
void Emm_V5_Vel_Control(uint8_t addr, uint8_t dir, uint16_t vel, uint8_t acc, bool snF)
{
  uint8_t cmd[16] = {0};

  // ×°ÔØÃüÁî
  cmd[0] =  addr;                       // µØÖ·
  cmd[1] =  0xF6;                       // ¹¦ÄÜÂë
  cmd[2] =  dir;                        // ·½Ïò
  cmd[3] =  (uint8_t)(vel >> 8);        // ËÙ¶È(RPM)¸ß8Î»×Ö½Ú
  cmd[4] =  (uint8_t)(vel >> 0);        // ËÙ¶È(RPM)µÍ8Î»×Ö½Ú
  cmd[5] =  acc;                        // ¼ÓËÙ¶È£¬×¢Òâ£º0ÊÇÖ±½ÓÆô¶¯
  cmd[6] =  snF;                        // ¶à»úÍ¬²½ÔË¶¯±êÖ¾
  cmd[7] =  0x6B;                       // Ğ£Ñé×Ö½Ú
  
  // ·¢ËÍÃüÁî
  usart_SendCmd(cmd, 8);
}

/**
  * @brief    Î»ÖÃÄ£Ê½
  * @param    addr£ºµç»úµØÖ·
  * @param    dir £º·½Ïò        £¬0ÎªCW£¬ÆäÓàÖµÎªCCW
  * @param    vel £ºËÙ¶È(RPM)   £¬·¶Î§0 - 5000RPM
  * @param    acc £º¼ÓËÙ¶È      £¬·¶Î§0 - 255£¬×¢Òâ£º0ÊÇÖ±½ÓÆô¶¯
  * @param    clk £ºÂö³åÊı      £¬·¶Î§0- (2^32 - 1)¸ö
  * @param    raF £ºÏàÎ»/¾ø¶Ô±êÖ¾£¬falseÎªÏà¶ÔÔË¶¯£¬trueÎª¾ø¶ÔÖµÔË¶¯
  * @param    snF £º¶à»úÍ¬²½±êÖ¾ £¬falseÎª²»ÆôÓÃ£¬trueÎªÆôÓÃ
  * @retval   µØÖ· + ¹¦ÄÜÂë + ÃüÁî×´Ì¬ + Ğ£Ñé×Ö½Ú
  */
void Emm_V5_Pos_Control(uint8_t addr, uint8_t dir, uint16_t vel, uint8_t acc, uint32_t clk, bool raF, bool snF)
{
  uint8_t cmd[16] = {0};

  // ×°ÔØÃüÁî
  cmd[0]  =  addr;                      // µØÖ·
  cmd[1]  =  0xFD;                      // ¹¦ÄÜÂë
  cmd[2]  =  dir;                       // ·½Ïò
  cmd[3]  =  (uint8_t)(vel >> 8);       // ËÙ¶È(RPM)¸ß8Î»×Ö½Ú
  cmd[4]  =  (uint8_t)(vel >> 0);       // ËÙ¶È(RPM)µÍ8Î»×Ö½Ú 
  cmd[5]  =  acc;                       // ¼ÓËÙ¶È£¬×¢Òâ£º0ÊÇÖ±½ÓÆô¶¯
  cmd[6]  =  (uint8_t)(clk >> 24);      // Âö³åÊı(bit24 - bit31)
  cmd[7]  =  (uint8_t)(clk >> 16);      // Âö³åÊı(bit16 - bit23)
  cmd[8]  =  (uint8_t)(clk >> 8);       // Âö³åÊı(bit8  - bit15)
  cmd[9]  =  (uint8_t)(clk >> 0);       // Âö³åÊı(bit0  - bit7 )
  cmd[10] =  raF;                       // ÏàÎ»/¾ø¶Ô±êÖ¾£¬falseÎªÏà¶ÔÔË¶¯£¬trueÎª¾ø¶ÔÖµÔË¶¯
  cmd[11] =  snF;                       // ¶à»úÍ¬²½ÔË¶¯±êÖ¾£¬falseÎª²»ÆôÓÃ£¬trueÎªÆôÓÃ
  cmd[12] =  0x6B;                      // Ğ£Ñé×Ö½Ú
  
  // ·¢ËÍÃüÁî
  usart_SendCmd(cmd, 13);
}

/**
  * @brief    Á¢¼´Í£Ö¹£¨ËùÓĞ¿ØÖÆÄ£Ê½¶¼Í¨ÓÃ£©
  * @param    addr  £ºµç»úµØÖ·
  * @param    snF   £º¶à»úÍ¬²½±êÖ¾£¬falseÎª²»ÆôÓÃ£¬trueÎªÆôÓÃ
  * @retval   µØÖ· + ¹¦ÄÜÂë + ÃüÁî×´Ì¬ + Ğ£Ñé×Ö½Ú
  */
void Emm_V5_Stop_Now(uint8_t addr, bool snF)
{
  uint8_t cmd[16] = {0};
  
  // ×°ÔØÃüÁî
  cmd[0] =  addr;                       // µØÖ·
  cmd[1] =  0xFE;                       // ¹¦ÄÜÂë
  cmd[2] =  0x98;                       // ¸¨ÖúÂë
  cmd[3] =  snF;                        // ¶à»úÍ¬²½ÔË¶¯±êÖ¾
  cmd[4] =  0x6B;                       // Ğ£Ñé×Ö½Ú
  
  // ·¢ËÍÃüÁî
  usart_SendCmd(cmd, 5);
}

/**
  * @brief    ¶à»úÍ¬²½ÔË¶¯
  * @param    addr  £ºµç»úµØÖ·
  * @retval   µØÖ· + ¹¦ÄÜÂë + ÃüÁî×´Ì¬ + Ğ£Ñé×Ö½Ú
  */
void Emm_V5_Synchronous_motion(uint8_t addr)
{
  uint8_t cmd[16] = {0};
  
  // ×°ÔØÃüÁî
  cmd[0] =  addr;                       // µØÖ·
  cmd[1] =  0xFF;                       // ¹¦ÄÜÂë
  cmd[2] =  0x66;                       // ¸¨ÖúÂë
  cmd[3] =  0x6B;                       // Ğ£Ñé×Ö½Ú
  
  // ·¢ËÍÃüÁî
  usart_SendCmd(cmd, 4);
}

/**
  * @brief    ÉèÖÃµ¥È¦»ØÁãµÄÁãµãÎ»ÖÃ
  * @param    addr  £ºµç»úµØÖ·
  * @param    svF   £ºÊÇ·ñ´æ´¢±êÖ¾£¬falseÎª²»´æ´¢£¬trueÎª´æ´¢
  * @retval   µØÖ· + ¹¦ÄÜÂë + ÃüÁî×´Ì¬ + Ğ£Ñé×Ö½Ú
  */
void Emm_V5_Origin_Set_O(uint8_t addr, bool svF)
{
  uint8_t cmd[16] = {0};
  
  // ×°ÔØÃüÁî
  cmd[0] =  addr;                       // µØÖ·
  cmd[1] =  0x93;                       // ¹¦ÄÜÂë
  cmd[2] =  0x88;                       // ¸¨ÖúÂë
  cmd[3] =  svF;                        // ÊÇ·ñ´æ´¢±êÖ¾£¬falseÎª²»´æ´¢£¬trueÎª´æ´¢
  cmd[4] =  0x6B;                       // Ğ£Ñé×Ö½Ú
  
  // ·¢ËÍÃüÁî
  usart_SendCmd(cmd, 5);
}

/**
  * @brief    ĞŞ¸Ä»ØÁã²ÎÊı
  * @param    addr  £ºµç»úµØÖ·
  * @param    svF   £ºÊÇ·ñ´æ´¢±êÖ¾£¬falseÎª²»´æ´¢£¬trueÎª´æ´¢
  * @param    o_mode £º»ØÁãÄ£Ê½£¬0Îªµ¥È¦¾Í½ü»ØÁã£¬1Îªµ¥È¦·½Ïò»ØÁã£¬2Îª¶àÈ¦ÎŞÏŞÎ»Åö×²»ØÁã£¬3Îª¶àÈ¦ÓĞÏŞÎ»¿ª¹Ø»ØÁã
  * @param    o_dir  £º»ØÁã·½Ïò£¬0ÎªCW£¬ÆäÓàÖµÎªCCW
  * @param    o_vel  £º»ØÁãËÙ¶È£¬µ¥Î»£ºRPM£¨×ª/·ÖÖÓ£©
  * @param    o_tm   £º»ØÁã³¬Ê±Ê±¼ä£¬µ¥Î»£ººÁÃë
  * @param    sl_vel £ºÎŞÏŞÎ»Åö×²»ØÁã¼ì²â×ªËÙ£¬µ¥Î»£ºRPM£¨×ª/·ÖÖÓ£©
  * @param    sl_ma  £ºÎŞÏŞÎ»Åö×²»ØÁã¼ì²âµçÁ÷£¬µ¥Î»£ºMa£¨ºÁ°²£©
  * @param    sl_ms  £ºÎŞÏŞÎ»Åö×²»ØÁã¼ì²âÊ±¼ä£¬µ¥Î»£ºMs£¨ºÁÃë£©
  * @param    potF   £ºÉÏµç×Ô¶¯´¥·¢»ØÁã£¬falseÎª²»Ê¹ÄÜ£¬trueÎªÊ¹ÄÜ
  * @retval   µØÖ· + ¹¦ÄÜÂë + ÃüÁî×´Ì¬ + Ğ£Ñé×Ö½Ú
  */
void Emm_V5_Origin_Modify_Params(uint8_t addr, bool svF, uint8_t o_mode, uint8_t o_dir, uint16_t o_vel, uint32_t o_tm, uint16_t sl_vel, uint16_t sl_ma, uint16_t sl_ms, bool potF)
{
  uint8_t cmd[32] = {0};
  
  // ×°ÔØÃüÁî
  cmd[0] =  addr;                       // µØÖ·
  cmd[1] =  0x4C;                       // ¹¦ÄÜÂë
  cmd[2] =  0xAE;                       // ¸¨ÖúÂë
  cmd[3] =  svF;                        // ÊÇ·ñ´æ´¢±êÖ¾£¬falseÎª²»´æ´¢£¬trueÎª´æ´¢
  cmd[4] =  o_mode;                     // »ØÁãÄ£Ê½£¬0Îªµ¥È¦¾Í½ü»ØÁã£¬1Îªµ¥È¦·½Ïò»ØÁã£¬2Îª¶àÈ¦ÎŞÏŞÎ»Åö×²»ØÁã£¬3Îª¶àÈ¦ÓĞÏŞÎ»¿ª¹Ø»ØÁã
  cmd[5] =  o_dir;                      // »ØÁã·½Ïò
  cmd[6]  =  (uint8_t)(o_vel >> 8);     // »ØÁãËÙ¶È(RPM)¸ß8Î»×Ö½Ú
  cmd[7]  =  (uint8_t)(o_vel >> 0);     // »ØÁãËÙ¶È(RPM)µÍ8Î»×Ö½Ú 
  cmd[8]  =  (uint8_t)(o_tm >> 24);     // »ØÁã³¬Ê±Ê±¼ä(bit24 - bit31)
  cmd[9]  =  (uint8_t)(o_tm >> 16);     // »ØÁã³¬Ê±Ê±¼ä(bit16 - bit23)
  cmd[10] =  (uint8_t)(o_tm >> 8);      // »ØÁã³¬Ê±Ê±¼ä(bit8  - bit15)
  cmd[11] =  (uint8_t)(o_tm >> 0);      // »ØÁã³¬Ê±Ê±¼ä(bit0  - bit7 )
  cmd[12] =  (uint8_t)(sl_vel >> 8);    // ÎŞÏŞÎ»Åö×²»ØÁã¼ì²â×ªËÙ(RPM)¸ß8Î»×Ö½Ú
  cmd[13] =  (uint8_t)(sl_vel >> 0);    // ÎŞÏŞÎ»Åö×²»ØÁã¼ì²â×ªËÙ(RPM)µÍ8Î»×Ö½Ú 
  cmd[14] =  (uint8_t)(sl_ma >> 8);     // ÎŞÏŞÎ»Åö×²»ØÁã¼ì²âµçÁ÷(Ma)¸ß8Î»×Ö½Ú
  cmd[15] =  (uint8_t)(sl_ma >> 0);     // ÎŞÏŞÎ»Åö×²»ØÁã¼ì²âµçÁ÷(Ma)µÍ8Î»×Ö½Ú 
  cmd[16] =  (uint8_t)(sl_ms >> 8);     // ÎŞÏŞÎ»Åö×²»ØÁã¼ì²âÊ±¼ä(Ms)¸ß8Î»×Ö½Ú
  cmd[17] =  (uint8_t)(sl_ms >> 0);     // ÎŞÏŞÎ»Åö×²»ØÁã¼ì²âÊ±¼ä(Ms)µÍ8Î»×Ö½Ú
  cmd[18] =  potF;                      // ÉÏµç×Ô¶¯´¥·¢»ØÁã£¬falseÎª²»Ê¹ÄÜ£¬trueÎªÊ¹ÄÜ
  cmd[19] =  0x6B;                      // Ğ£Ñé×Ö½Ú
  
  // ·¢ËÍÃüÁî
  usart_SendCmd(cmd, 20);
}

/**
  * @brief    ´¥·¢»ØÁã
  * @param    addr   £ºµç»úµØÖ·
  * @param    o_mode £º»ØÁãÄ£Ê½£¬0Îªµ¥È¦¾Í½ü»ØÁã£¬1Îªµ¥È¦·½Ïò»ØÁã£¬2Îª¶àÈ¦ÎŞÏŞÎ»Åö×²»ØÁã£¬3Îª¶àÈ¦ÓĞÏŞÎ»¿ª¹Ø»ØÁã
  * @param    snF   £º¶à»úÍ¬²½±êÖ¾£¬falseÎª²»ÆôÓÃ£¬trueÎªÆôÓÃ
  * @retval   µØÖ· + ¹¦ÄÜÂë + ÃüÁî×´Ì¬ + Ğ£Ñé×Ö½Ú
  */
void Emm_V5_Origin_Trigger_Return(uint8_t addr, uint8_t o_mode, bool snF)
{
  uint8_t cmd[16] = {0};
  
  // ×°ÔØÃüÁî
  cmd[0] =  addr;                       // µØÖ·
  cmd[1] =  0x9A;                       // ¹¦ÄÜÂë
  cmd[2] =  o_mode;                     // »ØÁãÄ£Ê½£¬0Îªµ¥È¦¾Í½ü»ØÁã£¬1Îªµ¥È¦·½Ïò»ØÁã£¬2Îª¶àÈ¦ÎŞÏŞÎ»Åö×²»ØÁã£¬3Îª¶àÈ¦ÓĞÏŞÎ»¿ª¹Ø»ØÁã
  cmd[3] =  snF;                        // ¶à»úÍ¬²½ÔË¶¯±êÖ¾£¬falseÎª²»ÆôÓÃ£¬trueÎªÆôÓÃ
  cmd[4] =  0x6B;                       // Ğ£Ñé×Ö½Ú
  
  // ·¢ËÍÃüÁî
  usart_SendCmd(cmd, 5);
}

/**
  * @brief    Ç¿ÖÆÖĞ¶Ï²¢ÍË³ö»ØÁã
  * @param    addr  £ºµç»úµØÖ·
  * @retval   µØÖ· + ¹¦ÄÜÂë + ÃüÁî×´Ì¬ + Ğ£Ñé×Ö½Ú
  */
void Emm_V5_Origin_Interrupt(uint8_t addr)
{
  uint8_t cmd[16] = {0};
  
  // ×°ÔØÃüÁî
  cmd[0] =  addr;                       // µØÖ·
  cmd[1] =  0x9C;                       // ¹¦ÄÜÂë
  cmd[2] =  0x48;                       // ¸¨ÖúÂë
  cmd[3] =  0x6B;                       // Ğ£Ñé×Ö½Ú
  
  // ·¢ËÍÃüÁî
  usart_SendCmd(cmd, 4);
}

/**
  * @brief    ÌĞÇºÏŸÎ»ÖƒÄ£Ê½
  * @param    addr  	Â£ÂºÂµç»ºÂµØ–Â·
  * @param    dir     Â£ÂºÂ·Â½Ï²										Â£Â¬0ÎªCWÂ£Â¬Æ¤Ó ÖµÎªCCW
  * @param    acc     Â£ÂºÂ¼Ó‹Ù¼Ó‹Ù¶È¨RPM/s)			Â£Â¬0ÎªCWÂ£Â¬Æ¤Ó ÖµÎªCCW
  * @param    dec     Â£ÂºÂ¼ÃµË™Â¼Ó‹Ù¶È¨RPM/s)			Â£Â¬0ÎªCWÂ£Â¬Æ¤Ó ÖµÎªCCW
  * @param    velocityÂ£Âº×®Â´ó‹™¶È¨RPM)					Â£Â¬Â·Â¶Î§0.0 - 4000.0RPM
  * @param    positionÂ£ÂºÎ»Öƒ(Â¡ã©‰							Â£Â¬Â·Â¶Î§0.0Â¡ã­ (2^32 - 1)Â¡ãŠ  * @param    raf     Â£ÂºÏ Î»Î»Öƒ/Â¾Ã¸Â¶ÔÂ»ÖƒÂ±ê–¾	Â£Â¬0ÎªÏ Â¶ÔÂ»ÖƒÂ£Â¬Æ¤Ó ÖµÎªÂ¾Ã¸Â¶ÔÂ»Öƒ
  * @param    snF     Â£ÂºÂ¶à»ºÍ¬Â²Â½Â±ê–¾						Â£Â¬0ÎªÂ²Â»Æ´ÓƒÂ£Â¬Æ¤Ó ÖµÆ´Óƒ
  * @retval   ÂµØ–Â· + Â¹Â¦ÄœÂ« + Ã¼Ãî—´Ì¬ + Ğ£Ñ©×–Â½Ú
  */
void ZDT_X42_V2_Traj_Position_Control(uint8_t addr, uint8_t dir, uint16_t acc, uint16_t dec, float velocity, float position, uint8_t raf, uint8_t snF)
{
  uint8_t cmd[32] = {0}; uint16_t vel = 0; uint32_t pos = 0;

  // Â½Â«Ë™Â¶ÈºÍÂ»ÖƒÂ·Å´ó±°±Â¶Â·Â¢ËÂ¹Ã½È¥
  vel = (uint16_t)ABS(velocity * 10.0f); pos = (uint32_t)ABS(position * 10.0f);

  // ×°Ô˜Ã¼ÃîŠ  cmd[0]  =  addr;                      // ÂµØ–Â·
  cmd[1]  =  0xFD;                      // Â¹Â¦ÄœÂ«
  cmd[2]  =  dir;                       // Â·Ã»ÂºÅ£Â¨Â·Â½Ï²Â£Â©
  cmd[3]  =  (uint8_t)(acc >> 8);       // Â¼Ó‹Ù¼Ó‹Ù¶È¨RPM/s)Â¸ß¸Î»×–Â½Ú
  cmd[4]  =  (uint8_t)(acc >> 0);       // Â¼Ó‹Ù¼Ó‹Ù¶È¨RPM/s)ÂµÍ¸Î»×–Â½Ú  
  cmd[5]  =  (uint8_t)(dec >> 8);       // Â¼ÃµË™Â¼Ó‹Ù¶È¨RPM/s)Â¸ß¸Î»×–Â½Ú
  cmd[6]  =  (uint8_t)(dec >> 0);       // Â¼ÃµË™Â¼Ó‹Ù¶È¨RPM/s)ÂµÍ¸Î»×–Â½Ú  
  cmd[7]  =  (uint8_t)(vel >> 8);       // ×®Â´ó‹™¶È¨RPM)Â¸ß¸Î»×–Â½Ú
  cmd[8]  =  (uint8_t)(vel >> 0);       // ×®Â´ó‹™¶È¨RPM)ÂµÍ¸Î»×–Â½Ú 
  cmd[9]  =  (uint8_t)(pos >> 24);      // Î»Öƒ(bit24 - bit31)
  cmd[10] =  (uint8_t)(pos >> 16);      // Î»Öƒ(bit16 - bit23)
  cmd[11] =  (uint8_t)(pos >> 8);       // Î»Öƒ(bit8  - bit15)
  cmd[12] =  (uint8_t)(pos >> 0);       // Î»Öƒ(bit0  - bit7 )
  cmd[13] =  raf;                       // Ï Î»Î»Öƒ/Â¾Ã¸Â¶ÔÂ»ÖƒÂ±ê–¾
  cmd[14] =  snF;                       // Â¶à»ºÍ¬Â²Â½Ô‹Â¶Â¯Â±ê–¾
  cmd[15] =  0x6B;                      // Ğ£Ñ©×–Â½Ú
  
  // Â·Â¢ËÃ¼ÃîŠ  usart_SendCmd(cmd, 16);
}
