#include <assert.h>
#include "scene.h"
#include "gsys_device_configurator.h"
#include "gsys_ebike_data_collection.h"
#include "gsys_rx_data_decoder.h"

#include "gsys_canbus_fifo.h"
#include "gsys_frame_remote.h"
#include "canbus_driver.h"
#include "proj_global.h"
#include "layer1.h"
/* widgets:
Layer1
Layer1_Background1
*/

// =============================== Protobuf ==================================================
#include "app_menuProto.pb.h"
#include "pb_decode.h"
#include "pb_encode.h"
#include "pb.h"
// =============================== Protobuf ==================================================

#if defined(_HMI20_DASH2_)
DataSource data_source = DataSource_DASH2;
#elif defined(_HMI20_GOMINI_)
DataSource data_source = DataSource_GOMINI;
#elif defined(_HMI20_EVO3_)
DataSource data_source = DataSource_EVO3;
#endif

#if defined(_HMI20_DASH2_)
uint16_t cfg_typ = 0x0B;
#elif defined(_HMI20_GOMINI_)
uint16_t cfg_typ = 0x0E;
#elif defined(_HMI20_EVO3_)
uint16_t cfg_typ = 0x0C;
#endif

typedef struct{
    uint32_t        unlock_show_cnt;
    uint8_t         elok_alms_chk;
    DisplayModeEnum di_mod_chk;
}Elock_Parameter_t;

static Elock_Parameter_t elock;

// ---------------------------------- AES功能 ------------------------------------------------------
#include "AES.h"

void aes_encrypt_with_pin(uint8_t aes_key_box, uint8_t *user_pin_code, uint32_t timestamp, uint8_t *aes_encode) {

    uint8_t padded_pin[8]    = {0};
    uint8_t timestamp_le[4];
    uint8_t user_xor_buf[8];
    uint8_t aes_input[16]    = {0};// aes_input[12~15] 固定為 0x00（可留作未來擴充用途）

    memset(aes_input, 0x00, 16);

    memcpy(padded_pin, user_pin_code, 8);

    memcpy(timestamp_le, &timestamp, 4);//MCU預設為小端序

    user_xor_buf[0] = padded_pin[0] ^ timestamp_le[3];
    user_xor_buf[1] = padded_pin[1] ^ timestamp_le[2];
    user_xor_buf[2] = padded_pin[2] ^ timestamp_le[1];
    user_xor_buf[3] = padded_pin[3] ^ timestamp_le[0];
    user_xor_buf[4] = padded_pin[4] ^ timestamp_le[3];
    user_xor_buf[5] = padded_pin[5] ^ timestamp_le[2];
    user_xor_buf[6] = padded_pin[6] ^ timestamp_le[1];
    user_xor_buf[7] = padded_pin[7] ^ timestamp_le[0];

    memcpy(&aes_input[0], user_xor_buf, 8);
    memcpy(&aes_input[8], timestamp_le, 4);

    AES_Encode(aes_key_box, aes_input);

    memcpy(aes_encode, aes_input, 16);
}

bool aes_decrypt_with_pin(uint8_t aes_key_box, uint8_t *sg_pin_code, uint8_t *aes_encode) {

    uint8_t padded_pin[8]    = {0};
    uint8_t timestamp_le[4];
    uint8_t sg_xor_buf[8];
    uint8_t aes_output[16]   = {0};// aes_input[12~15] 固定為 0x00（可留作未來擴充用途）

    memcpy(aes_output, aes_encode, 16);

    AES_Decode(aes_key_box, aes_output);

    memcpy(padded_pin, sg_pin_code, 8);

    memcpy(timestamp_le, &aes_output[8], 4);

    sg_xor_buf[0] = padded_pin[0] ^ timestamp_le[3];
    sg_xor_buf[1] = padded_pin[1] ^ timestamp_le[2];
    sg_xor_buf[2] = padded_pin[2] ^ timestamp_le[1];
    sg_xor_buf[3] = padded_pin[3] ^ timestamp_le[0];
    sg_xor_buf[4] = padded_pin[4] ^ timestamp_le[3];
    sg_xor_buf[5] = padded_pin[5] ^ timestamp_le[2];
    sg_xor_buf[6] = padded_pin[6] ^ timestamp_le[1];
    sg_xor_buf[7] = padded_pin[7] ^ timestamp_le[0];

    // 若 sg_xor_buf 與 aes_output[0~7] 相符，表示 PIN + timestamp 對應正確
    if(memcmp(&aes_output[0], &sg_xor_buf[0], 8) == 0)
    {
        return true;//比對成功，可解鎖
    }
    else
    {
        return false;//比對失敗，不可解鎖
    }

}

void aes_function_check(){

    // -------------------- AES功能確認 --------------------------------------
    AES_Init();

    // =========== AES 編碼 ==============================
    uint8_t  aes_encode[16]   = {0};
    uint8_t  user_pin_code[8] = {3, 1, 5, 8, 0, 0, 0, 0};  // 模擬HMI輸入PIN = 3 1 5 8
    uint8_t  aes_key_box      = 3;                         // 使用第3鑰匙
    uint32_t timestamp        = 0x12345678;                // 模擬當下timestamp = 0x12345678

    aes_encrypt_with_pin(aes_key_box, user_pin_code, timestamp, aes_encode);

    AES_Init();
    // =========== AES 解碼 ===============================
    uint8_t  aes_decode[16] = {0};
    uint8_t  sg_pin_code[8] = {3, 1, 5, 8, 0, 0, 0, 0};   // 模擬SG儲存PIN = 3 1 5 8

    memcpy(aes_decode, aes_encode, 16);

    bool unlock = aes_decrypt_with_pin(aes_key_box, sg_pin_code, aes_decode);
    // -------------------- AES功能確認 --------------------------------------
}
// ---------------------------------- AES功能 ------------------------------------------------------

// =======================  演算後的 主、副電池轉換 ============================================
#define TRANS_RANGE 95

static uint8_t mbs_chk;  // 主電池狀態  (0x0 不顯示放電提示,  0x1 充電中,  0x2 放電中, 0x3 主副轉換中)
static uint8_t sbs_chk;  // 副電池狀態  (0x0 不顯示放電提示,  0x1 充電中,  0x2 放電中, 0x3 主副轉換中)

uint8_t  m_batt_trans;      // 主電池 轉換中的顯示狀態 0:非轉換中 1:轉換中 2:轉換完成前往目前電量
uint16_t m_batt_trans_idx;  // 主電池 轉換動畫(1:轉換中) 剩餘幀數
uint8_t  m_batt_trans_lvl;  // 主電池 轉換過程中 icon顯示的電量% 

uint8_t  s_batt_trans;      // 副電池 轉換中的顯示狀態 0:非轉換中 1:轉換中 2:轉換完成前往目前電量
uint16_t s_batt_trans_idx;  // 副電池 轉換動畫(1:轉換中) 剩餘幀數
uint8_t  s_batt_trans_lvl;  // 副電池 轉換過程中 icon顯示的電量% 

uint8_t battLevel_main;  // SG演算後的主電池電量 > 100 EX: 0xFF Icon劃一撇表示不存在 電量數值顯示 -- %
uint8_t battLevel_sub;   // SG演算後的副電池電量 > 100 EX: 0xFF Icon消失表示不存在   電量數值顯示 -- % 

void main_battery_trans_det(){

    battLevel_main = get_SG_RemoteDisplayDataPage5()->Msg.algo_main_rsoc;

    // 確認主電池狀態改變
    if (mbs_chk != get_SG_RemoteDisplayDataPage5()->Msg.mbs) {
        mbs_chk = get_SG_RemoteDisplayDataPage5()->Msg.mbs;

        if (mbs_chk == 0x3) { // 偵測到 主轉換
            m_batt_trans = 1;
            m_batt_trans_idx = (TRANS_RANGE * 3) + battLevel_main - (100 - TRANS_RANGE);  // 依照目前電量設置剩餘幀數
        }
    }

    // ====================== 主電池轉換 ===============================
    if (m_batt_trans) {

        if (m_batt_trans == 1) {
            if (m_batt_trans_idx >= (TRANS_RANGE * 3)) {
                m_batt_trans_lvl = m_batt_trans_idx - (TRANS_RANGE * 3) + (100 - TRANS_RANGE);                  // Now >> 0
            } else if (m_batt_trans_idx >= (TRANS_RANGE * 2)) {
                m_batt_trans_lvl = TRANS_RANGE - (m_batt_trans_idx - (TRANS_RANGE * 2)) + (100 - TRANS_RANGE);  // 0 >> 0
            } else if (m_batt_trans_idx >= TRANS_RANGE) {
                m_batt_trans_lvl = m_batt_trans_idx - TRANS_RANGE + (100 - TRANS_RANGE);
            } else {
                m_batt_trans_lvl = TRANS_RANGE - m_batt_trans_idx + (100 - TRANS_RANGE);
            }
        }

        if (m_batt_trans == 2) {
            if (m_batt_trans_lvl > battLevel_main) {
                m_batt_trans_lvl--;
            } else {
                m_batt_trans = 0;
            }
        }

        if (m_batt_trans == 1) {
            if (m_batt_trans_idx > 0) m_batt_trans_idx--;
            else {
                m_batt_trans = 2;
            }
        }
    }
    // ====================== 主電池轉換 ===============================
}

void sub_battery_trans_det(){

    battLevel_sub  = get_SG_RemoteDisplayDataPage5()->Msg.algo_sub_rsoc;

    // 確認主電池狀態改變
    if (sbs_chk != get_SG_RemoteDisplayDataPage5()->Msg.sbs) {
        sbs_chk = get_SG_RemoteDisplayDataPage5()->Msg.sbs;

        if (sbs_chk == 0x3) { // 偵測到 副轉換
            s_batt_trans = 1;
            s_batt_trans_idx = (TRANS_RANGE * 3) + battLevel_sub - (100 - TRANS_RANGE);
        }
    }

    // ====================== 副電池轉換 ===============================
    if (s_batt_trans) {

        if (s_batt_trans == 1) {
            if (s_batt_trans_idx >= (TRANS_RANGE * 3)) {
                s_batt_trans_lvl = s_batt_trans_idx - (TRANS_RANGE * 3) + (100 - TRANS_RANGE);
            } else if (s_batt_trans_idx >= (TRANS_RANGE * 2)) {
                s_batt_trans_lvl = TRANS_RANGE - (s_batt_trans_idx - (TRANS_RANGE * 2)) + (100 - TRANS_RANGE);
            } else if (s_batt_trans_idx >= TRANS_RANGE) {
                s_batt_trans_lvl = s_batt_trans_idx - TRANS_RANGE + (100 - TRANS_RANGE);
            } else {
                s_batt_trans_lvl = TRANS_RANGE - s_batt_trans_idx + (100 - TRANS_RANGE);
            }
        }

        if (s_batt_trans == 2) {
            if (s_batt_trans_lvl > battLevel_sub) {
                s_batt_trans_lvl--;
            } else {
                s_batt_trans = 0;
            }
        }

        if (s_batt_trans == 1) {
            if (s_batt_trans_idx > 0) s_batt_trans_idx--;
            else {
                s_batt_trans = 2;
            }
        }
    }
    // ====================== 主電池轉換 ===============================
}
// =======================  演算後的 主、副電池轉換 ============================================

#define VERSION_TABLE_SIZE 11

// ========== External Image Version Check =====================
#include <png.h>

uint8_t read_png_version(const char *filename) {

    uint8_t ret_ver = 0;

    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        printf("File open error\n");
        set_image_error();
        return 0;
    }

    png_structp png = png_create_read_struct(PNG_LIBPNG_VER_STRING, NULL, NULL, NULL);
    if (!png) {
        fclose(fp);
        set_image_error();
        return 0;
    }

    png_infop info = png_create_info_struct(png);
    if (!info) {
        png_destroy_read_struct(&png, NULL, NULL);
        fclose(fp);
        set_image_error();
        return 0;
    }

    if (setjmp(png_jmpbuf(png))) {
        png_destroy_read_struct(&png, &info, NULL);
        fclose(fp);
        set_image_error();
        return 0;
    }

    png_init_io(png, fp);
    png_read_info(png, info);

    png_textp text_ptr;
    int num_text;
    png_get_text(png, info, &text_ptr, &num_text);

    for (int i = 0; i < num_text; i++) {
        if (strcmp(text_ptr[i].key, "VER") == 0) {
            ret_ver = atoi(text_ptr[i].text);
            break;
        }
    }

    png_destroy_read_struct(&png, &info, NULL);
    fclose(fp);

    if (ret_ver == 0)
        set_image_error();

    return ret_ver;
}

void check_external_image_version(){

    printf("\n===================== External Image Version Check ============================\n");

    uint8_t version_of_basic = read_png_version((const char *)"B:/image/basic_002.png");
    printf("version_of_basic: %d\n", version_of_basic);

    uint8_t version_of_bat_bar_horizontal = read_png_version((const char *)"B:/image/bat_bar_horizontal.png");
    printf("version_of_bat_bar_horizontal: %d\n", version_of_bat_bar_horizontal);

    uint8_t version_of_bat_bar_vertical = read_png_version((const char *)"B:/image/bat_bar_vertical.png");
    printf("version_of_bat_bar_vertical: %d\n", version_of_bat_bar_vertical);

    uint8_t version_of_icon36px = read_png_version((const char *)"B:/image/icon36px_002.png");
    printf("version_of_icon36px: %d\n", version_of_icon36px);

    uint8_t version_of_icon128px = read_png_version((const char *)"B:/image/icon128px_002.png");
    printf("version_of_icon128px: %d\n", version_of_icon128px);

    uint8_t version_of_navigation = read_png_version((const char *)"B:/image/navigation_001.png");
    printf("version_of_navigation: %d\n", version_of_navigation);

    uint8_t version_of_radar_side_bar = read_png_version((const char *)"B:/image/radar_side_bar_001.png");
    printf("version_of_radar_side_bar: %d\n", version_of_radar_side_bar);

    uint8_t version_of_Wlcm_liv_icon = read_png_version((const char *)"B:/image/Wlcm_liv_icon.png");
    printf("version_of_Wlcm_liv_icon: %d\n", version_of_Wlcm_liv_icon);

    uint8_t version_of_Wlcm_momentum_icon = read_png_version((const char *)"B:/image/Wlcm_momentum_icon.png");
    printf("version_of_Wlcm_momentum_icon: %d\n", version_of_Wlcm_momentum_icon);

    uint8_t version_of_Wlcm_rush_icon = read_png_version((const char *)"B:/image/Wlcm_rush_icon.png");
    printf("version_of_Wlcm_rush_icon: %d\n", version_of_Wlcm_rush_icon);

    printf("===================== External Image Version Check ============================\n\n");

    set_versionTable_at_index(1, version_of_basic);
    set_versionTable_at_index(2, version_of_bat_bar_horizontal);
    set_versionTable_at_index(3, version_of_bat_bar_vertical);
    set_versionTable_at_index(4, version_of_icon36px);
    set_versionTable_at_index(5, version_of_icon128px);
    set_versionTable_at_index(6, version_of_navigation);
    set_versionTable_at_index(7, version_of_radar_side_bar);
    set_versionTable_at_index(8, version_of_Wlcm_liv_icon);
    set_versionTable_at_index(9, version_of_Wlcm_momentum_icon);
    set_versionTable_at_index(10, version_of_Wlcm_rush_icon);

    set_versionTable_size(VERSION_TABLE_SIZE);
}
// ========== External Image Version Check =====================

// =======================  hex string 與 uint8 互相轉換 ==============================
void uint8_to_hex_string(const uint8_t *data, size_t length, char *hex_string) {
    for (size_t i = 0; i < length; i++) {
        sprintf(hex_string + i * 2, "%02x", data[i]);
    }
    hex_string[length * 2] = '\0';
}

int hex_char_to_int(char c) {
    if ('0' <= c && c <= '9') return c - '0';
    if ('a' <= c && c <= 'f') return c - 'a' + 10;
    if ('A' <= c && c <= 'F') return c - 'A' + 10;
    return -1;
}

int hex_string_to_uint8(const char *hex_string, uint8_t *data, size_t data_len) {
    size_t hex_len = strlen(hex_string);
    if (hex_len % 2 != 0 || hex_len / 2 > data_len) return -1;

    for (size_t i = 0; i < hex_len / 2; i++) {
        int high = hex_char_to_int(hex_string[i * 2]);
        int low = hex_char_to_int(hex_string[i * 2 + 1]);

        if (high == -1 || low == -1) return -1;
        data[i] = (uint8_t)((high << 4) | low);
    }
    return 0;
}
// =======================  hex string 與 uint8 互相轉換 ==============================

#if defined(_HMI20_EVO3_)
// ===================== EXIT MENU Delay =========================
static uint8_t exit_menu_delay = 0;

void set_exit_menu_delay(){
    exit_menu_delay = 7;  // (7-1) * 17 = 102 ms
}

void ExitMenuProcess(){

    if (exit_menu_delay > 0) {
        if (exit_menu_delay == 1) {
            SetDisplayCommand(REMOTE_CMD_EXIT_MENU_ON_HMI_DEVICE);
        }
        exit_menu_delay--;
    }
}
// ===================== EXIT MENU Delay =========================
#endif

// 問 RideDash Passive data 1 取得 RideDash Firmware Version 與 Hardware Version
void Ask_RideDash_FW_HW(){

    CanMessage_t canTxMsg;

    uint8_t           length = 0;           // Initialize the length of data
    RemoteFrame_ID_t  remoteFrame = {0};    // Define a structure to hold CAN message header information

    // Configure the remote frame header
    remoteFrame.std.mogp = Motion_Passive_data_1;
    remoteFrame.std.rqgp = get_device_cfg()->node_of_role;
    remoteFrame.std.rsgp = Node_Display;

    // Configure the CanMessage_t structure
    canTxMsg.ID = remoteFrame.Id;        // Set the CAN message ID based on the remote frame
    canTxMsg.DLC = length;               // Set the data length code
    canTxMsg.IDE = Standard;             // Set the identifier type to standard
    canTxMsg.RTR = RemoteFrame;          // Set the remote transmission request to data frame

    enqueue_CanTxMsg(canTxMsg);
}

// 問 Sub EnergyPak Passive data 1 取得 Sub EnergyPak Firmware Version  與 Hardware Version 與  PSN
void Ask_SubEnergyPak_FW_PSN(){

    CanMessage_t canTxMsg;

    uint8_t           length = 0;           // Initialize the length of data
    RemoteFrame_ID_t  remoteFrame = {0};    // Define a structure to hold CAN message header information

    // Configure the remote frame header
    remoteFrame.std.mogp = Motion_Passive_data_1;
    remoteFrame.std.rqgp = get_device_cfg()->node_of_role;
    remoteFrame.std.rsgp = Node_SubEnergyPack;

    // Configure the CanMessage_t structure
    canTxMsg.ID  = remoteFrame.Id;       // Set the CAN message ID based on the remote frame
    canTxMsg.DLC = length;               // Set the data length code
    canTxMsg.IDE = Standard;             // Set the identifier type to standard
    canTxMsg.RTR = RemoteFrame;          // Set the remote transmission request to data frame

    enqueue_CanTxMsg(canTxMsg);
}

// 問 EnergyPak Passive data 1 取得 EnergyPak Firmware Version 與 Hardware Version 與 PSN
void Ask_EnergyPak_FW_PSN(){

    CanMessage_t canTxMsg;

    uint8_t           length = 0;           // Initialize the length of data
    RemoteFrame_ID_t  remoteFrame = {0};    // Define a structure to hold CAN message header information

    // Configure the remote frame header
    remoteFrame.std.mogp = Motion_Passive_data_1;
    remoteFrame.std.rqgp = get_device_cfg()->node_of_role;
    remoteFrame.std.rsgp = Node_EnergyPack;

    // Configure the CanMessage_t structure
    canTxMsg.ID  = remoteFrame.Id;       // Set the CAN message ID based on the remote frame
    canTxMsg.DLC = length;               // Set the data length code
    canTxMsg.IDE = Standard;             // Set the identifier type to standard
    canTxMsg.RTR = RemoteFrame;          // Set the remote transmission request to data frame

    enqueue_CanTxMsg(canTxMsg);
}

// 問 DriveChain Passive data 1 取得 SyncDrive Firmware Version 與 Hardware Version 與 PSN
void Ask_SyncDrive_FW_PSN(){

    CanMessage_t canTxMsg;

    uint8_t           length = 0;           // Initialize the length of data
    RemoteFrame_ID_t  remoteFrame = {0};    // Define a structure to hold CAN message header information

    // Configure the remote frame header
    remoteFrame.std.mogp = Motion_Passive_data_1;
    remoteFrame.std.rqgp = get_device_cfg()->node_of_role;
    remoteFrame.std.rsgp = Node_DriveChain;

    // Configure the CanMessage_t structure
    canTxMsg.ID  = remoteFrame.Id;       // Set the CAN message ID based on the remote frame
    canTxMsg.DLC = length;               // Set the data length code
    canTxMsg.IDE = Standard;             // Set the identifier type to standard
    canTxMsg.RTR = RemoteFrame;          // Set the remote transmission request to data frame

    enqueue_CanTxMsg(canTxMsg);
}

// 問 Giant-application Passive data 1 取得 SG PSN
void Ask_SmartGataway_PSN(){

    CanMessage_t canTxMsg;

    uint8_t           length = 0;           // Initialize the length of data
    RemoteFrame_ID_t  remoteFrame = {0};    // Define a structure to hold CAN message header information

    // Configure the remote frame header
    remoteFrame.std.mogp = Motion_Passive_data_1;
    remoteFrame.std.rqgp = get_device_cfg()->node_of_role;
    remoteFrame.std.rsgp = Node_GiantApplication;

    // Configure the CanMessage_t structure
    canTxMsg.ID  = remoteFrame.Id;       // Set the CAN message ID based on the remote frame
    canTxMsg.DLC = length;               // Set the data length code
    canTxMsg.IDE = Standard;             // Set the identifier type to standard
    canTxMsg.RTR = RemoteFrame;          // Set the remote transmission request to data frame

    enqueue_CanTxMsg(canTxMsg);
}

// 問 SG Passive data 1 取得 Firmware Version & Hardware Version
void Ask_SmartGateway_FW_HW(){

    CanMessage_t canTxMsg;

    uint8_t           length = 0;           // Initialize the length of data
    RemoteFrame_ID_t  remoteFrame = {0};    // Define a structure to hold CAN message header information

    // Configure the remote frame header
    remoteFrame.std.mogp = Motion_Passive_data_1;
    remoteFrame.std.rqgp = get_device_cfg()->node_of_role;
    remoteFrame.std.rsgp = Node_SmartGateway;

    // Configure the CanMessage_t structure
    canTxMsg.ID  = remoteFrame.Id;       // Set the CAN message ID based on the remote frame
    canTxMsg.DLC = length;               // Set the data length code
    canTxMsg.IDE = Standard;             // Set the identifier type to standard
    canTxMsg.RTR = RemoteFrame;          // Set the remote transmission request to data frame

    enqueue_CanTxMsg(canTxMsg);
}

// 問 SG Passive data 4 取得 Frame Number
void Ask_FrameNumber_From_SG(){

    CanMessage_t canTxMsg;

    uint8_t           length = 0;           // Initialize the length of data
    RemoteFrame_ID_t  remoteFrame = {0};    // Define a structure to hold CAN message header information

    // Configure the remote frame header
    remoteFrame.std.mogp = Motion_Passive_data_4;
    remoteFrame.std.rqgp = get_device_cfg()->node_of_role;
    remoteFrame.std.rsgp = Node_SmartGateway;

    // Configure the CanMessage_t structure
    canTxMsg.ID  = remoteFrame.Id;       // Set the CAN message ID based on the remote frame
    canTxMsg.DLC = length;               // Set the data length code
    canTxMsg.IDE = Standard;             // Set the identifier type to standard
    canTxMsg.RTR = RemoteFrame;          // Set the remote transmission request to data frame

    enqueue_CanTxMsg(canTxMsg);
}

// ============ Menu Option Parameter =================
uint8_t  ant_broadcast_exist = 0;
uint8_t  sys_ant_broadcast   = 0;
uint32_t sys_ant_lev_id      = 0;

uint8_t sys_first_use = 1;
uint8_t sys_lang = LANG_EN; // LANG_ZH
uint8_t sys_unit = 0;       // 0:Metric  1:Imperial

uint8_t sys_tpms_unit = 0;  // 0 預設，走系統Default   1 公制 (kg, km, °C, bar, etc.)   2 英制 (lbs, mile, °F, psi, etc.)

uint8_t sys_backlight_auto = 0;  // 0:固定  1:自動

uint8_t sys_radar_config_exist = 0;
uint8_t sys_radar_alarm_func  = 0;  // 0:OFF  1:ON
uint8_t sys_radar_alarm_sound = 0;  // 0:OFF  1:ON

uint32_t date_year  = 2024;
uint8_t  date_month = 12;
uint8_t  date_day   = 31;

uint32_t set_date_year;
uint8_t  set_date_month;
uint8_t  set_date_day;

uint8_t time_hour   = 23;
uint8_t time_minute = 59;

uint8_t set_time_hour;
uint8_t set_time_minute;

uint8_t backlight_auto_exist = 0;
uint8_t dayMode_value   = 10;
uint8_t nightMode_value = 2;
uint8_t fixMode_value   = 6;

uint8_t brightness_mode_exist = 0;
BrightnessMode brightness_mode = BrightnessMode_BRIGHTNESS_MODE_DEFAULT;

uint8_t shimano_eshift_calibration_exist = 0;

uint8_t sys_psn[17] = "Unknown";

uint16_t  psi_max = 1200; // 0.1 PSI
uint16_t  psi_min =  300; // 0.1 PSI

uint16_t  giant_front_psi_max = 1200; // 0.1 PSI
uint16_t  giant_front_psi_min =  300; // 0.1 PSI

uint16_t  giant_rear_psi_max = 1200; // 0.1 PSI
uint16_t  giant_rear_psi_min =  300; // 0.1 PSI

bool sys_eDropper_exisit        = true;
bool sys_Remote_Air_Left_exisit = true;
// ------------------------------------------------------------
pthread_mutex_t scan_list_lock = PTHREAD_MUTEX_INITIALIZER;

void scan_list_mutex_lock() {
    pthread_mutex_lock(&scan_list_lock);
}

void scan_list_mutex_unlock() {
    pthread_mutex_unlock(&scan_list_lock);
}
// ------------------------------------------------------------------------

static RemoteAirInfo sys_remote_airs[5];

static AccessoryScanResult sys_acc_scan_result;

void clear_acc_scan_result() {

    scan_list_mutex_lock();
    memset(&sys_acc_scan_result, 0x00, sizeof(AccessoryScanResult)); // 清空Scan列表
    scan_list_mutex_unlock();
}

#ifdef _WIN32
void fake_scan_ergo5_data_for_win32_debug() {

    // Scan Accessory 區
    sys_acc_scan_result.scan_complete = false;
    sys_acc_scan_result.devices_count = 3;

    sys_acc_scan_result.devices[0].device_type = AccessoryDeviceType_ACCESSORY_REMOTE_AIR;
    sys_acc_scan_result.devices[0].has_mac_id  = true;
    sys_acc_scan_result.devices[0].has_name    = true;
    sys_acc_scan_result.devices[0].has_rssi    = true;
    sys_acc_scan_result.devices[0].rssi        = -51;
    sys_acc_scan_result.devices[0].protocol    = ProtocolType_BLE;
    strcpy(sys_acc_scan_result.devices[0].mac_id, "D0DBE00DF10D");
    strcpy(sys_acc_scan_result.devices[0].name, "RideControl Ergo 5");

    sys_acc_scan_result.devices[1].device_type = AccessoryDeviceType_ACCESSORY_REMOTE_AIR;
    sys_acc_scan_result.devices[1].has_mac_id  = true;
    sys_acc_scan_result.devices[1].has_name    = true;
    sys_acc_scan_result.devices[1].has_rssi    = true;
    sys_acc_scan_result.devices[1].rssi        = -66;
    sys_acc_scan_result.devices[1].protocol    = ProtocolType_BLE;
    strcpy(sys_acc_scan_result.devices[1].mac_id, "A1DBE00DF10D");
    strcpy(sys_acc_scan_result.devices[1].name, "RideControl Ergo 5");

    sys_acc_scan_result.devices[2].device_type = AccessoryDeviceType_ACCESSORY_REMOTE_AIR;
    sys_acc_scan_result.devices[2].has_mac_id  = true;
    sys_acc_scan_result.devices[2].has_name    = true;
    sys_acc_scan_result.devices[2].has_rssi    = true;
    sys_acc_scan_result.devices[2].rssi        = -74;
    sys_acc_scan_result.devices[2].protocol    = ProtocolType_BLE;
    strcpy(sys_acc_scan_result.devices[2].mac_id, "B2DBE00DF10D");
    strcpy(sys_acc_scan_result.devices[2].name, "RideControl Ergo 5");
}
#endif

#if defined(_HMI20_GOMINI_)
// ========= ALS k_factor ===========
static float k_factor = 0.0f;
static uint8_t k_factor_update = 0;

float get_k_factor(){
    return k_factor;
}
// ========= ALS k_factor ===========
#endif

static uint32_t sys_proto_version;

uint8_t sys_frame_number[18] = "Unknown";

uint8_t sys_sg_model_name[30] = "Unknown";
uint8_t sys_sg_fw_ver[11]     = "Unknown";
uint8_t sys_sg_hw_ver[11]     = "Unknown";
uint8_t sys_sg_psn[17]        = "Unknown";
uint8_t sys_sg_mac[20]        = "Unknown";

uint8_t sys_syncdrive_model_name[64] = "Unknown";
uint8_t sys_syncdrive_fw_ver[32]     = "Unknown";
uint8_t sys_syncdrive_hw_ver[32]     = "Unknown";
uint8_t sys_syncdrive_psn[17]        = "Unknown";

uint8_t sys_energypak_exist = 0;
uint8_t sys_energypak_model_name[64] = "Unknown";
uint8_t sys_energypak_fw_ver[32]     = "Unknown";
uint8_t sys_energypak_hw_ver[32]     = "Unknown";
uint8_t sys_energypak_psn[17]        = "Unknown";

uint8_t sys_subEnergypak_exist = 0;
uint8_t sys_subEnergypak_model_name[64] = "Unknown";
uint8_t sys_subEnergypak_fw_ver[32]     = "Unknown";
uint8_t sys_subEnergypak_hw_ver[32]     = "Unknown";
uint8_t sys_subEnergypak_psn[17]        = "Unknown";

uint8_t sys_rm1_exist = 0;
uint8_t sys_rm1_model_name[64] = "Unknown";
uint8_t sys_rm1_fw_ver[32]     = "Unknown";
uint8_t sys_rm1_hw_ver[32]     = "Unknown";
uint8_t sys_rm1_psn[17]        = "Unknown";

uint8_t sys_rm2_exist = 0;
uint8_t sys_rm2_model_name[64] = "Unknown";
uint8_t sys_rm2_fw_ver[32]     = "Unknown";
uint8_t sys_rm2_hw_ver[32]     = "Unknown";
uint8_t sys_rm2_psn[17]        = "Unknown";

uint8_t sys_rm_count = 0;

uint8_t sys_dp_exist = 0;
uint8_t sys_dp_model_name[64] = "Unknown";
uint8_t sys_dp_fw_ver[32]     = "Unknown";
uint8_t sys_dp_hw_ver[32]     = "Unknown";
uint8_t sys_dp_psn[17]        = "Unknown";

uint8_t sys_radar_exist = 0;
uint8_t sys_radar_model_name[64] = "Unknown";
uint8_t sys_radar_fw_ver[32]     = "Unknown";
uint8_t sys_radar_hw_ver[32]     = "Unknown";
uint8_t sys_radar_psn[17]        = "Unknown";

uint8_t sys_tailLight_exist = 0;
uint8_t sys_tailLight_model_name[64] = "Unknown";
uint8_t sys_tailLight_fw_ver[32]     = "Unknown";
uint8_t sys_tailLight_hw_ver[32]     = "Unknown";
uint8_t sys_tailLight_psn[17]        = "Unknown";

#ifdef _WIN32
// PC Debug 模擬 前後輪存在 且已連線
uint8_t sys_giant_tpms_front_exist = 1;
uint8_t sys_giant_tpms_rear_exist  = 1;

uint8_t sys_giant_front_tpms_connected = 2;  // 0 未配對, 1 未連線, 2 已連線, 3 連線愈時
uint8_t sys_giant_rear_tpms_connected  = 2;
#else
uint8_t sys_giant_tpms_front_exist = 0;
uint8_t sys_giant_tpms_rear_exist  = 0;

uint8_t sys_giant_front_tpms_connected = 0;
uint8_t sys_giant_rear_tpms_connected  = 0;
#endif

GiantTpmsInfo sys_giant_tpms;
uint8_t sys_giant_tpms_front_mac_id[15] = "Unknown";
uint8_t sys_giant_tpms_rear_mac_id[15]  = "Unknown";

uint8_t sys_elock_exist          = 0;
uint8_t sys_power_lock           = 0;
uint8_t sys_auto_lock            = 0;  // {0: 30s}, {1: 60s}, {2: 120s}, {3: Off}
uint8_t sys_op_sound_of_lock     = 0;
uint8_t sys_motion_alarm_of_lock = 0;

uint8_t sys_aes_key_index = 0;

uint8_t sys_eshifting_exist = 0;
uint8_t sys_eshifting_model_name[64] = "Unknown";
uint8_t sys_eshifting_fw_ver[32]     = "Unknown";
uint8_t sys_eshifting_hw_ver[32]     = "Unknown";
uint8_t sys_eshifting_psn[17]        = "Unknown";
// ============ Menu Option Parameter =================

static const char Display_Mode_Strings[][50] = {
    "NULL                      ",
    "WALK_ASSISTANCE           ",
    "SHUTTING_DOWN             ",
    "SHUTDOWN                  ",
    "RESERVED_1                ",
    "RESERVED_2                ",
    "MANUAL_AUTO_SWITCHING     ",
    "SETTING_AUTO_SHIFT_CADENCE",
    "MANUAL_SHIFT              ",
    "SHIFTING_CALIBRATION      ",
    "CHARGE                    ",
    "MENU                      ",
    "FIRST_USE                 ",
    "RECOVERY                  ",
    "                          ",
    "                          ",
    "LOCK_COUNTDOWN            ",
    "LOCKED                    ",
    "PIN_ENTRY                 ",
    "INCORRECT_PIN             ",
    "ESHIFT_CALIBRATION_ADJUST ",
    "ESHIFT_CALIBRATION_GEAR   ",
};

static EBikeDataCollection_t *m_ebike;

static uint8_t brand_type = 0;

uint8_t brand_chk = 0xFF;

static uint8_t start_up = 0;

uint8_t GET_start_up(){

    return start_up;
}

static uint8_t assist_menu_show_chk = 0xFF;

//uint8_t sys_lang = LANG_EN; // LANG_ZH

uint8_t focus_page = 0;

void sys_first_use_check(){

    if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_NULL) {
        sys_first_use = 1;
    } else if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_FIRST_USE) {
        sys_first_use = 0;
    }
}

// ============ Assist Background =====================================
ITUSprite*Ast_BG_Sprite;

void set_AstBG_ui_level(uint8_t value){

    if (!Ast_BG_Sprite) {
        Ast_BG_Sprite = ituSceneFindWidget(&theScene, "Ast_BG_Sprite");
        assert(Ast_BG_Sprite);
    }

    ituSpriteGoto(Ast_BG_Sprite, value);
}
// ============ Assist Background =====================================

// ================== PTC =============================
static ProductionTestCommand_t *ptc = NULL;

// ================= HW Version ======================
static uint8_t hw_ver_update = 0;
static uint8_t ptc_fw_ver[3] = {0};

uint8_t *get_ptc_hw_version(){
    return ptc_fw_ver;
}
// ================= HW Version ======================

static void ptc_handler(ProductionTestCommand_t* ptc_input){

    if (ptc == NULL) {
        ptc = ptc_input;
    }

    static uint8_t ptc_en_chk;

    if (ptc_en_chk != ptc->enable) {

        if (ptc->enable == true) {
            SET_UI(STATE10_PTC);  // UI 進入產測模式
        }
        ptc_en_chk = ptc->enable;
    }

#if defined(_HMI20_GOMINI_)
    // ================= ALS k_factor ======================
    if (ptc->cmd == 0x7) {
        // 將 4bytes rawdata  轉成 float
        memcpy(&k_factor, ptc->parameter, sizeof(k_factor));
        k_factor_update = 1; // 執行寫入 Flash
    }
    // ================= ALS k_factor ======================
#endif

    // ================= HW Version ======================
    if (ptc->cmd == 0xB) {
        // 將 3bytes rawdata  轉成 uint8_t ptc_fw_ver[3]
        memcpy(ptc_fw_ver, ptc->parameter, sizeof(ptc_fw_ver));
        hw_ver_update = 1; // 執行寫入 Flash
    }
    // ================= HW Version ======================
}
// ================== PTC =============================

// ================================== PTC UI ================================================
ITUBackground* Layer1_Background1;
ITUColor spec_color = {255, 0x00, 0x00, 0x00};

void show_crosstalk(uint8_t index){

    if (index == 0) {
        spec_color = (ITUColor){ 255, 128, 128, 128 }; // Gray
        ituColorFill(Layer1_Background1->icon.surf, 0, 0, 240, 320, &spec_color);

        spec_color = (ITUColor){ 255, 0, 0, 0 }; // Black
        ituColorFill(Layer1_Background1->icon.surf, 80, 106, 80, 106, &spec_color);
    } else if (index == 1) {
        spec_color = (ITUColor){ 255, 255, 255, 255 }; // White
        ituColorFill(Layer1_Background1->icon.surf, 0, 0, 240, 320, &spec_color);

        spec_color = (ITUColor){ 255, 0, 0, 0 }; // Black
        ituColorFill(Layer1_Background1->icon.surf, 80, 106, 80, 106, &spec_color);
    }
}

void show_flicker(uint8_t index){

    if (index == 0) {
        spec_color = (ITUColor){ 255, 0, 0, 0 }; // Black
        ituColorFill(Layer1_Background1->icon.surf, 0, 0, 240, 320, &spec_color);

        spec_color = (ITUColor){ 255, 128, 128, 128 }; // Gray
        for (int y_pos = 0; y_pos < 320; y_pos++) {
            if (y_pos % 2 == 1) {
                ituColorFill(Layer1_Background1->icon.surf, 0, y_pos, 240, 1, &spec_color);
            }
        }

    } else if (index == 1) {
        spec_color = (ITUColor){ 255, 255, 255, 255 }; // White
        ituColorFill(Layer1_Background1->icon.surf, 0, 0, 240, 320, &spec_color);

        spec_color = (ITUColor){ 255, 0, 0, 0 }; // Black
        for (int y_pos = 0; y_pos < 320; y_pos++) {
            if (y_pos % 2 == 1) {
                ituColorFill(Layer1_Background1->icon.surf, 0, y_pos, 240, 1, &spec_color);
            }
        }
    }

}

void show_gamma_color(uint8_t r, uint8_t g, uint8_t b){

    spec_color = (ITUColor){ 255, r, g, b };
    ituColorFill(Layer1_Background1->icon.surf, 0, 0, 240, 320, &spec_color);
}

void show_chessboard_5x5(){

    //// 5x5 旗盤格
    for (int j = 0; j < 5; j++) {
        for (int i = 0; i < 5; i++) {

            if (j % 2 == 0) {
                if (i % 2 == 0) {
                    spec_color = (ITUColor){ 255, 255, 255, 255 }; // White
                    ituColorFill(Layer1_Background1->icon.surf, i * 48, j * 64, 48, 64, &spec_color);
                } else {
                    spec_color = (ITUColor){ 255, 0, 0, 0 }; // Black
                    ituColorFill(Layer1_Background1->icon.surf, i * 48, j * 64, 48, 64, &spec_color);
                }
            } else {
                if (i % 2 == 0) {
                    spec_color = (ITUColor){ 255, 0, 0, 0 }; // Black
                    ituColorFill(Layer1_Background1->icon.surf, i * 48, j * 64, 48, 64, &spec_color);
                } else {
                    spec_color = (ITUColor){ 255, 255, 255, 255 }; // White
                    ituColorFill(Layer1_Background1->icon.surf, i * 48, j * 64, 48, 64, &spec_color);
                }
            }
        }
    }
}

void PTC_ui_Initial(){

    if (!Layer1_Background1) {
        Layer1_Background1 = ituSceneFindWidget(&theScene, "Layer1_Background1");
        assert(Layer1_Background1);
    }

    if (ituWidgetIsVisible(Ast_BG_Sprite) == true)
        ituWidgetSetVisible(Ast_BG_Sprite, false);

    if (Layer1_Background1->icon.surf == NULL) {
        Layer1_Background1->icon.surf = ituCreateSurface(240, 320, 0, ITU_ARGB8888, NULL, 0);

        // 進入產測模式 直接顯示 crosstalk 測試畫面 index = 0
        show_crosstalk(0);
    }

}

void PTC_ui_DeInitial(){

    ituWidgetSetVisible(Ast_BG_Sprite, true);

    if (Layer1_Background1->icon.surf) {
        ituDestroySurface(Layer1_Background1->icon.surf);
        Layer1_Background1->icon.surf = NULL;
    }
}

void PTC_ui_Process(){

    static uint8_t ptc_en_chk;

    if (ptc_en_chk != ptc->enable) {
        if (ptc->enable == false) {
            PTC_ui_DeInitial();
            SET_UI(STATE4_RIDING);   // UI 離開產測模式
        }
        ptc_en_chk = ptc->enable;
    }

    if (ptc->enable == true) {

        if (ptc->cmd == 1) {   // 1: Cross talk
            show_crosstalk(ptc->parameter[0] % 2);
        }

        else if (ptc->cmd == 2) { // 2 Flicker
            show_flicker(ptc->parameter[0] % 2);
        }

        else if (ptc->cmd == 3) { // 3 Gamma
            show_gamma_color(ptc->parameter[0], ptc->parameter[1], ptc->parameter[2]);
        }

        else if (ptc->cmd == 4) { // 4 Image stick
            show_chessboard_5x5();
        }

#if defined(_HMI20_GOMINI_)
        // ======================= ALS k_factor =========================
        if (k_factor_update == 1) {

            // 將 float 轉成 4bytes rawdata
            uint8_t bytes[4];
            memcpy(bytes, &k_factor, sizeof(k_factor));

            // 4bytes rawdata 轉成 hex_string(ASCII)
            char hex_string[10];
            uint8_to_hex_string(bytes, 4, hex_string);

            // 寫入 Flash
            update_StringValue_to_ConfigJSON2_By_KEY("k_factor", (char*)hex_string);

            k_factor_update = 0;
        }
        // ======================= ALS k_factor =========================
#endif

        // ================= HW Version ======================
        if (hw_ver_update == 1) {

            // 3bytes rawdata 轉成 hex_string(ASCII)
            char hex_string[10];
            uint8_to_hex_string(ptc_fw_ver, 3, hex_string);

            // 寫入 Flash
            update_StringValue_to_ConfigJSON2_By_KEY("HW_VER", (char*)hex_string);

            InitializeDeviceConfig();

            hw_ver_update = 0;
        }
        // ================= HW Version ======================
    }

}
// ================================== PTC UI ================================================

// ==================================== Font Version Check ==================================================================
void get_newest_font_version(char* ver){

    // 載入 B:/font/ 目錄版號最新的字型檔
    DIR *dir;
    struct dirent *ent;
    char path[256];

    dir = opendir("B:/font/");

    printf("\n====================== Font Version Check ==========================\n");

    if (dir) {
        while ((ent = readdir(dir)) != NULL) {
            printf("%s\n", ent->d_name);

            if (strncmp(ent->d_name, "Gibson-Regular-SemiBold_NotoSansTC-JP-KR-Regular_", 49) == 0) {

                // ============ this ===========================
                char ver_this[10] = "";
                memcpy(ver_this, ver, 10);
                char* str_version = strndup(ver + 6, 3);  // EX: 001, 002, 003, 004 ....
                int   int_version = atoi(str_version);
                free(str_version);

                uint16_t this_version = int_version;

                // ============ next ===========================
                char ver_next[10] = "";
                memcpy(ver_next, ent->d_name + 49, 9);

                str_version = strndup(ver_next + 6, 3);  // EX: 001, 002, 003, 004 ....
                int_version = atoi(str_version);
                free(str_version);

                uint16_t next_version = int_version;

                // ============ compare ======================
                if (next_version > this_version) {
                    memcpy(ver, ver_next, 10);
                }

            }
        }
        closedir(dir);
    }

    char* str_font_version = strndup(ver + 6, 3);  // EX: 001, 002, 003, 004 ....
    int   int_font_version = atoi(str_font_version);
    free(str_font_version);

    printf("\nSelect Font Version: %d\n", int_font_version);

    set_versionTable_at_index(0, int_font_version);

    printf("====================== Font Version Check ==========================\n\n");

}

void delete_old_font_version(){

    // 確認 B:/font/ 目錄所有字型檔保留最新版, 刪除舊版
    char ver[10] = "";
    DIR *dir;
    struct dirent *ent;
    char path[256];

    dir = opendir("B:/font/");

    uint8_t font_cnt = 0;

    if (dir) {
        while ((ent = readdir(dir)) != NULL) {
            //printf("%s\n", ent->d_name);

            if (strncmp(ent->d_name, "Gibson-Regular-SemiBold_NotoSansTC-JP-KR-Regular_", 49) == 0) {

                // ============ this ===========================
                char ver_this[10] = "";
                memcpy(ver_this, ver, 10);
                char* str_version = strndup(ver + 6, 3);  // EX: 001, 002, 003, 004 ....
                int   int_version = atoi(str_version);
                free(str_version);

                uint16_t this_version = int_version;

                // ============ next ===========================
                char ver_next[10] = "";
                memcpy(ver_next, ent->d_name + 49, 9);

                str_version = strndup(ver_next + 6, 3);  // EX: 001, 002, 003, 004 ....
                int_version = atoi(str_version);
                free(str_version);

                uint16_t next_version = int_version;

                // ============ compare ======================
                if (next_version > this_version) {
                    memcpy(ver, ver_next, 10);
                }

                // 發現字型檔案 >= 1, 保留版號較新的, 刪除舊字型
                if (font_cnt >= 1) {
                    char delete_file[256] = "";

                    if (next_version > this_version) {
                        sprintf(delete_file, "B:/font/Gibson-Regular-SemiBold_NotoSansTC-JP-KR-Regular_%s.ttf", ver_this);
                    } else if (next_version < this_version) {
                        sprintf(delete_file, "B:/font/Gibson-Regular-SemiBold_NotoSansTC-JP-KR-Regular_%s.ttf", ver_next);
                    }
                    printf("\nrm %s\n\n", delete_file);
                    remove(delete_file);
                }
                font_cnt++;
            }
        }
        closedir(dir);
    }

    ioctl(ITP_DEVICE_NOR, ITP_IOCTL_FLUSH, NULL);
}

void Load_External_Font(){

    char font_ver[10] = "";

    // 取得 B:/font/ 內最新版本的字型檔 EX: 241013002
    get_newest_font_version((char*)&font_ver);

    // 確定有抓到字型版本才載入B:/font/內的字型, 否則使用內部預設字型(只能顯示歐洲語系的 Gibson-Regular-SemiBold)
    if (strcmp(font_ver, "") != 0) {
        char font_path[256] = "";
        sprintf(font_path, "B:/font/Gibson-Regular-SemiBold_NotoSansTC-JP-KR-Regular_%s.ttf", font_ver);
        printf("font_path %s\n", font_path);

        ituFtLoadFont(0, font_path, ITU_GLYPH_8BPP);

        delete_old_font_version();
    }
}

// ==================================== Font Version Check ==================================================================

bool Layer1_OnEnter(ITUWidget* widget, char* param)
{

    Default_DataScreens();
    // ====== Load Font =========
    Load_External_Font();
    // ====== Load Font =========

    return true;
}

pthread_mutex_t lock;

UI_State_t ui;
UI_State_t ui_chk = STATE_NULL; // 偵測狀態改變 only process 1 time

void SET_UI(UI_State_t state){
    ui = state;
}

UI_State_t GET_UI(){
    return ui;
}

bool is_ui_change(){

    if (ui_chk != ui) {

        // ----- 從 E-Shift Adjustment 回到 MENU 不重新載入  --------
        if (ui_chk == STATE17_ESHIFT_CAL && ui == STATE8_MENU) {
            ui_chk = ui;
            return false;
        }
        // ----- 從 E-Shift Adjustment 回到 MENU 不重新載入  --------

        ui_chk = ui;
        return true;
    }
    return false;
}

void Refresh_UI(){
    ui_chk = STATE_NULL;

    // 離開Service Mode重置 elock相關參數
    elock.di_mod_chk      = 0xFF;
    elock.elok_alms_chk   = 0xFF;
    elock.unlock_show_cnt = 0;
}

void ui_wrench_ble_icon_display_process(){

    static uint32_t t_cnt;

    // xxxxxxxxxxxxxxxxxxxxxx Top Bar xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
    static uint8_t out_ble;
    static uint8_t out_wrench;
    static uint8_t toggle_1s;

    uint8_t  sys_ble    = m_ebike->statusNotification.bluetoothConnected;
    uint8_t  sys_wrench = (m_ebike->errorStatus.all_errors == 0) ? false : true;

    if (t_cnt % 60 == 0) {
        if (sys_ble == true && sys_wrench == true) { //板手 & 藍芽 同時都要顯示時 2個輪流顯示1秒切換
            toggle_1s = (toggle_1s == true) ? false : true;

            if (toggle_1s) {
                out_ble = true;
                out_wrench = false;
            } else {
                out_ble = false;
                out_wrench = true;
            }
        } else { // 沒有同時需要顯示的狀況 bypass out
            out_ble    = sys_ble;
            out_wrench = sys_wrench;
        }
    }
    // demo 藍芽連線 Icon圖示: ui顯示 (依照助力顯示不同顏色)
    set_Tbar_ui_bluetooth(out_ble, m_ebike->assistanceStatus.assistLevelLCD);
    set_Tbar_ui_wrench(out_wrench);
    // xxxxxxxxxxxxxxxxxxxxxx Top Bar xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

    t_cnt++;
}

void UI_TopBar_Process(){

    static uint32_t t_cnt;

    // xxxxxxxxxxx 主、副電池 轉換偵測 xxxxxxxxxxxxxx
    main_battery_trans_det();
    sub_battery_trans_det();
    // xxxxxxxxxxx 主、副電池 轉換偵測 xxxxxxxxxxxxxx

    // *** Top Bar 需要獨立處理避免Icon顯示延遲 ***
    // ===================================== Top Bar =====================================================================================
    // 藍芽連線 Icon圖示: ui顯示 (依照助力顯示不同顏色)
    ui_wrench_ble_icon_display_process();
    //set_Tbar_ui_bluetooth(m_ebike->statusNotification.bluetoothConnected, m_ebike->assistanceStatus.assistLevelLCD);
    // 頭燈 Icon圖示: ui顯示
    set_Tbar_ui_headlight(true, m_ebike->statusNotification.lightStatus);

    // xxxxxxxxxxxxxxxxxxxxxxxxx 主、副電池 Icon顯示 xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
    // 電池電量 Icon圖示: ui顯示
    if (m_batt_trans == 0) {
        set_Tbar_ui_battlevel(true, battLevel_main);   // 主電池 正常顯示
    } else {
        set_Tbar_ui_battlevel(true, m_batt_trans_lvl); // 主電池 轉換動畫
    }

    // 確認副電池是否接上
    bool sub_batt_exist = (battLevel_sub > 100) ? false : true;

    if (s_batt_trans == 0) {
        set_Tbar_ui_Subbattlevel(sub_batt_exist, battLevel_sub);    // 副電池 正常顯示
    } else {
        set_Tbar_ui_Subbattlevel(sub_batt_exist, s_batt_trans_lvl); // 副電池 轉換動畫
    }

    // 放電動畫顯示
    if (m_batt_trans == 0) {
        if (mbs_chk == 2) battery_main_discharge_ui_process(true);
        else              battery_main_discharge_ui_process(false);
    } else {
        battery_main_discharge_ui_process(false);  // 轉換中不顯示放電動畫
    }

    if (s_batt_trans == 0) {
        if (sbs_chk == 2) battery_sub_discharge_ui_process(true);
        else              battery_sub_discharge_ui_process(false);
    }else {
        battery_sub_discharge_ui_process(false);  // 轉換中不顯示放電動畫
    }
    // xxxxxxxxxxxxxxxxxxxxxxxxx 主、副電池 Icon顯示 xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

    // 電池電量 Text數值: 0 ~ 100% ui顯示
    set_Tbar_ui_battValue(true, m_ebike->systemStatus.systemStateOfCharge);

    if (get_EShift_OperationMode()->Msg.rvd != 0xFF && m_ebike->eShiftingSystem.activity == 0) {    //  SG 沒有認到 E-Shift && HMI 有看到 E-Shift 0x701 的CAN ID
        set_Tbar_ui_shift_info(true, 3, 0xFF); // 直接顯示 "C --"

    } else {
        // 變速模式 & 檔位 ui顯示
        uint16_t shft_val = 0;
        if (m_ebike->eShiftingSystem.operationMode == 1) {        // 自動變速->目標踏頻
            shft_val = m_ebike->eShiftingSystem.desiredCadence;
        } else if (m_ebike->eShiftingSystem.operationMode == 2) { // 手動變速->檔位
            shft_val = m_ebike->eShiftingSystem.rear_gearIndex;
        }
        set_Tbar_ui_shift_info(m_ebike->eShiftingSystem.activity, m_ebike->eShiftingSystem.operationMode, shft_val);
    }

    // 現在時間 ui顯示
    //xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
    int8_t utc_zone  = get_SG_SensorsTimeStampPage1()->Msg.utc; // 15分鐘為單位  GMT+8 = +32

    // 算出 加上UTC時區 後的 timestamp
    time_t timestamp = (time_t)get_SG_SensorsTimeStampPage1()->Msg.t_stamp + (time_t)utc_zone * 15 * 60;

    if (timestamp < 946684800UL) {
        // 如果 SG20 傳來的時間早於 2000/01/01 00:00:00，則強制設定為該時間。
        timestamp = 946684800UL;
    } else if (timestamp >= 4102444740UL) {
        // 如果 SG20 傳來的時間超出 2099/12/31 23:59:00，則強制設定為該時間。
        timestamp = 4102444740UL;
    }

    struct tm *utc_time = gmtime(&timestamp);

    set_Tbar_ui_current_time(m_ebike->timeInfo.enable, utc_time->tm_hour, utc_time->tm_min);
    //xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

    Tbar_ui_process();
    // ===================================== Top Bar =====================================================================================

    t_cnt++;
}

void UI_RidingData_Process(){

    // ============================= Riding Data =======================================================================================
    static uint32_t t_cnt;
    t_cnt++;

    Rd_Layer_init(getDataScreenPageNum(), &focus_page, m_ebike->assistanceStatus.assistLevelLCD, data_screens);
    
    static UIRidingData_t riding_data;
    riding_data.speed          = m_ebike->ridingData.instantaneous.bikeSpeed;
    riding_data.remainingrange = m_ebike->assistanceStatus.remainingRange;
    riding_data.distance       = m_ebike->ridingData.accumulated.tripDistance;
    riding_data.triptime       = m_ebike->ridingData.accumulated.tripTime;
    if(t_cnt % 12 == 0) 
        riding_data.cadence    = m_ebike->ridingData.instantaneous.cadence / 10;
    riding_data.odo            = m_ebike->systemStatus.odometer;
    riding_data.time           = m_ebike->timeInfo.currentHour * 60 + m_ebike->timeInfo.currentMinute;
    riding_data.calories       = m_ebike->workoutGoal.caloriesBurned;
    riding_data.elevation      = m_ebike->ridingData.nonInstantaneous.altitude;
    riding_data.phonebattery   = m_ebike->statusNotification.phoneBattery;
    riding_data.avgspeed       = m_ebike->ridingData.nonInstantaneous.averageSpeed;
    riding_data.avgcadence     = m_ebike->ridingData.nonInstantaneous.averageCadence / 10;
    riding_data.power          = m_ebike->ridingData.nonInstantaneous.cyclingPower / 10;
    riding_data.avgpower       = m_ebike->ridingData.nonInstantaneous.averagePower / 10;
    riding_data.batterylevel   = m_ebike->systemStatus.systemStateOfCharge;
    riding_data.mainbattery    = m_ebike->energyPackStatus.relativeStateOfCharge;
    riding_data.subbattery     = m_ebike->subEnergyPackStatus.relativeStateOfCharge;
    riding_data.heartrate      = m_ebike->ridingData.nonInstantaneous.heartRateValue;
    riding_data.maxspeed       = m_ebike->ridingData.nonInstantaneous.maximumSpeed;
    riding_data.maxpower       = m_ebike->ridingData.nonInstantaneous.maximumPower / 10;
    riding_data.maxcadence     = m_ebike->ridingData.nonInstantaneous.maximumCadence / 10;

    riding_data.frontTPMS      = get_SG_SensorsTimeStampPage2()->Msg.ft_psi / 10;
    riding_data.rearTPMS       = get_SG_SensorsTimeStampPage3()->Msg.rt_psi / 10;

    riding_data.frontTPMS_conn = get_SG_SensorsTimeStampPage2()->Msg.ft_conn;
    riding_data.rearTPMS_conn  = get_SG_SensorsTimeStampPage3()->Msg.rt_conn;

    riding_data.nav_distToIns1 = m_ebike->navigationInfo.distanceToFirstAction;
    riding_data.nav_eda        = m_ebike->navigationInfo.estimatedDistanceToArrival;
    riding_data.nav_eta        = m_ebike->navigationInfo.estimatedTimeOfArrival;
    riding_data.nav_ins1       = m_ebike->navigationInfo.firstInstruction;
    riding_data.nav_ins2       = m_ebike->navigationInfo.nextInstruction;
    riding_data.nav_en         = m_ebike->navigationInfo.activity;

    // 前 TPMS 警報 Icon 是否閃爍
    if (riding_data.frontTPMS_conn == 0x2) {
        if (get_SG_SensorsTimeStampPage2()->Msg.ft_psi > get_SG_SensorsTimeStampPage2()->Msg.ft_max || get_SG_SensorsTimeStampPage2()->Msg.ft_psi < get_SG_SensorsTimeStampPage2()->Msg.ft_min) riding_data.frontTPMS_Alarm = 1;
        else riding_data.frontTPMS_Alarm = 0;
    } else {
        riding_data.frontTPMS_Alarm = 0;
    }

    // 後 TPMS 警報 Icon 是否閃爍
    if (riding_data.rearTPMS_conn == 0x2) {
        if (get_SG_SensorsTimeStampPage3()->Msg.rt_psi > get_SG_SensorsTimeStampPage3()->Msg.rt_max || get_SG_SensorsTimeStampPage3()->Msg.rt_psi < get_SG_SensorsTimeStampPage3()->Msg.rt_min) riding_data.rearTPMS_Alarm = 1;
        else riding_data.rearTPMS_Alarm = 0;
    } else {
        riding_data.rearTPMS_Alarm = 0;
    }

    //Refresh_RidingData(data_screens, riding_data, m_ebike->systemStatus.unitSystem, m_ebike->assistanceStatus.assistLevelLCD, sys_lang);
    Refresh_RidingData(data_screens, riding_data, sys_unit, m_ebike->assistanceStatus.assistLevelLCD, sys_lang);
    // ============================= Riding Data =======================================================================================
}

uint8_t UI_StartupTPMS_play(){

    static uint32_t t_cnt;
    t_cnt++;

    uint8_t assist_baground_in_startupTpms = 6;

    Stpms_Layer_init(assist_baground_in_startupTpms); //固定 Auto顏色背景

    static UIRidingData_t riding_data;

    riding_data.frontTPMS      = get_SG_SensorsTimeStampPage2()->Msg.ft_psi / 10;
    riding_data.rearTPMS       = get_SG_SensorsTimeStampPage3()->Msg.rt_psi / 10;

    riding_data.frontTPMS_conn = get_SG_SensorsTimeStampPage2()->Msg.ft_conn;
    riding_data.rearTPMS_conn  = get_SG_SensorsTimeStampPage3()->Msg.rt_conn;

    // 前 TPMS 警報 Icon 是否閃爍
    if (riding_data.frontTPMS_conn == 0x2) {
        if (get_SG_SensorsTimeStampPage2()->Msg.ft_psi > get_SG_SensorsTimeStampPage2()->Msg.ft_max || get_SG_SensorsTimeStampPage2()->Msg.ft_psi < get_SG_SensorsTimeStampPage2()->Msg.ft_min) riding_data.frontTPMS_Alarm = 1;
        else riding_data.frontTPMS_Alarm = 0;
    } else {
        riding_data.frontTPMS_Alarm = 0;
    }

    // 後 TPMS 警報 Icon 是否閃爍
    if (riding_data.rearTPMS_conn == 0x2) {
        if (get_SG_SensorsTimeStampPage3()->Msg.rt_psi > get_SG_SensorsTimeStampPage3()->Msg.rt_max || get_SG_SensorsTimeStampPage3()->Msg.rt_psi < get_SG_SensorsTimeStampPage3()->Msg.rt_min) riding_data.rearTPMS_Alarm = 1;
        else riding_data.rearTPMS_Alarm = 0;
    } else {
        riding_data.rearTPMS_Alarm = 0;
    }

    uint8_t finish = StartupTPMS_Info_play(riding_data, sys_unit, assist_baground_in_startupTpms, sys_lang);
    return finish;
}


void slf_event_handler(Slf_EventType_t evt, void* value){

    if (evt == SLF_EVT_TURN_ON_OFF_FRONT_LIGHT) {
#if defined(_HMI20_GOMINI_) || defined(_HMI20_DASH2_ )
        SetRemoteButtonCommand(REMOTE_CMD_TOGGLE_LIGHT_STATE);
#elif defined(_HMI20_EVO3_)
        SetDisplayCommand(REMOTE_CMD_TOGGLE_LIGHT_STATE);
#endif
    }

    if (evt == SLF_EVT_GET_FRONT_LIGHT_STATUS) {
        if (m_ebike->statusNotification.lightStatus == LIGHT_OFF) {
            *(bool*)value = false;
        } else if (m_ebike->statusNotification.lightStatus == LIGHT_NORMAL_ON) {
            *(bool*)value = true;
        }
    }

    if (evt == SLF_EVT_GET_PROTOBUF_VERSION) {
        *(uint32_t*)value = sys_proto_version;
    }

    if (evt == SLF_EVT_GET_LEFT_REMOTE_CONNECTED) {
        for (int i = 0; i < 15; i++) {
            if (get_gsysRemoteAirsData(i)->dev_role == 1) { // Left Remote Air 連線狀態
                *(uint8_t*)value = get_gsysRemoteAirsData(i)->dev_conn;
                break;
            }
        }
    }

    if (evt == SLF_EVT_GET_RIGHT_REMOTE_CONNECTED) {
        for (int i = 0; i < 15; i++) {
            if (get_gsysRemoteAirsData(i)->dev_role == 2) { // Right Remote Air 連線狀態
                *(uint8_t*)value = get_gsysRemoteAirsData(i)->dev_conn;
                break;
            }
        }
    }

    if (evt == SLF_EVT_FORGET_REMOTE_AIR_LEFT) {
        Send_Forget_Left_Remote_Air_ToSG_proto();
    }

    if (evt == SLF_EVT_FORGET_REMOTE_AIR_RIGHT) {
        Send_Forget_Right_Remote_Air_ToSG_proto();
    }

    if (evt == SLF_EVT_GET_LEFT_REMOTE_AIR_INFO) {
        for (int i = 0; i < 5; i++) {
            if (sys_remote_airs[i].type == RemoteAirType_REMOTE_AIR_TYPE_LEFT) {
                *(RemoteAirInfo*)value = sys_remote_airs[i];
                break;
            }
        }
    }

    if (evt == SLF_EVT_GET_RIGHT_REMOTE_AIR_INFO) {
        for (int i = 0; i < 5; i++) {
            if (sys_remote_airs[i].type == RemoteAirType_REMOTE_AIR_TYPE_RIGHT) {
                *(RemoteAirInfo*)value = sys_remote_airs[i];
                break;
            }
        }
    }

    if (evt == SLF_EVT_CHECK_REMOTE_AIR_LEFT_EXIST) {
        for (int i = 0; i < 5; i++) {
            if (sys_remote_airs[i].type == RemoteAirType_REMOTE_AIR_TYPE_LEFT) {
                *(uint8_t*)value = 1;
                break;
            }
        }
    }

    if (evt == SLF_EVT_CHECK_REMOTE_AIR_RIGHT_EXIST) {
        for (int i = 0; i < 5; i++) {
            if (sys_remote_airs[i].type == RemoteAirType_REMOTE_AIR_TYPE_RIGHT) {
                *(uint8_t*)value = 1;
                break;
            }
        }
    }

    if (evt == SLF_EVT_BOND_SCAN_ACCESSORY) {

        AccessoryModule bond_accessory = {0};
        memcpy(&bond_accessory, (AccessoryModule*)value, sizeof(AccessoryModule));

        Send_Bond_Accessory_Request_ToSG_proto(bond_accessory);
    }

    if (evt == SLF_EVT_BOND_SCAN_REMOTE_AIR) {
        AccessoryModule bond_accessory = {0};
        memcpy(&bond_accessory, (AccessoryModule*)value, sizeof(AccessoryModule));

        Send_Bond_Remote_Air_Request_ToSG_proto(bond_accessory);
    }

    if (evt == SLF_EVT_STOP_SCAN_REMOTE_AIR) {
        Send_Stop_Scan_RemoteAir_Request_ToSG_proto();
    }

    if (evt == SLF_EVT_GET_SG_SCAN_RESULT) {
        *(AccessoryScanResult*)value = sys_acc_scan_result;

#ifdef _WIN32
        fake_scan_ergo5_data_for_win32_debug();
#endif
    }

    if (evt == SLF_EVT_SCAN_REMOTE_AIR_LEFT || evt == SLF_EVT_SCAN_REMOTE_AIR_RIGHT) {
        clear_acc_scan_result();
        Send_Scan_RemoteAir_Request_ToSG_proto();
    }

    if (evt == SLF_EVT_SCAN_TPMS_FRONT || evt == SLF_EVT_SCAN_TPMS_REAR) {
        clear_acc_scan_result();
        Send_Scan_TPMS_Request_ToSG_proto();
    }

    if (evt == SLF_EVT_FORGET_GIANT_TPMS_FRONT) {
        Send_Forget_Front_TPMS_ToSG_proto();
    }

    if (evt == SLF_EVT_FORGET_GIANT_TPMS_REAR) {
        Send_Forget_Rear_TPMS_ToSG_proto();
    }

    // ================ SHIMANO E-SHIFT 校正模式 ====================
    if (evt == SLF_EVT_GET_SG_ESHIFT_GEAR_INDEX) {
        *(uint8_t*)value = get_SG_EShifting()->Msg.w_gidr;
    }

    if (evt == SLF_EVT_GET_SG_ESHIFT_GEAR_OFFSET) {
        *(int8_t*)value = get_SG_EShifting()->Msg.gofs_w;
    }

    if (evt == SLF_EVT_GET_SG_DI_MOD) {
        uint8_t di_mod = m_ebike->systemStatus.displayMode;
        *(uint8_t*)value = di_mod;
    }

    if (evt == SLF_EVT_CHECK_SG_IN_ESHIFT_CAL) {

        uint8_t di_mod = m_ebike->systemStatus.displayMode;
        if ((di_mod == DISPLAY_MODE_ESHIFT_CALIBRATION_ADJUST) || (di_mod == DISPLAY_MODE_ESHIFT_CALIBRATION_GEAR)) { // di_mod == 0x14 or 0x15
            *(uint8_t*)value = 1;
        } else {
            *(uint8_t*)value = 0;
        }
    }

    if (evt == SLF_EVT_SET_UI_STATUS_ESHIFT_CAL) {
        if (GET_UI() == STATE8_MENU) {
            SET_UI(STATE17_ESHIFT_CAL);
        }
    }

    if (evt == SLF_EVT_SET_UI_STATUS_MENU) {
        if (GET_UI() == STATE17_ESHIFT_CAL) {
            SET_UI(STATE8_MENU);
        }
    }

    if (evt == SLF_EVT_CHECK_SHIMANO_ES_CAL_EXIST) {
        *(uint8_t*)value = shimano_eshift_calibration_exist;
    }

    if (evt == SLF_EVT_CHECK_REMOTE1_EXIST) {
        *(uint8_t*)value = sys_rm1_exist;
    }

    if (evt == SLF_EVT_CHECK_REMOTE2_EXIST) {
        *(uint8_t*)value = sys_rm2_exist;
    }

    if (evt == SLF_EVT_CHECK_RIGHT_RING_EXIST) {
#if defined(_HMI20_DASH2_) || defined(_HMI20_EVO3_)
        *(uint8_t*)value = get_Remote2CmdButtonStatus()->Msg.conn_rr;  // 確認總線上 Remote2 有連接 右邊Ring (Dash2 & EVO3)
#elif defined(_HMI20_GOMINI_)
        *(uint8_t*)value = get_remote2CmdBtnStatus()->Msg.conn_rr;     // 確認 Remote2 自己 右邊Ring GPIO偵測狀態是否連接 (Go Mini)
#endif
    }

    // ===========  TPMS單位單獨顯示 ===========================================
    if (evt == SLF_EVT_GET_TPMS_UNIT) {
        *(uint8_t*)value = sys_tpms_unit;  // 0 預設，走系統Default  1 公制 (kg, km, °C, bar, etc.)  2 英制 (lbs, mile, °F, psi, etc.)
    }

    // ============ ANT+ LEV Broadcast ============
    if (evt == SLF_EVT_CHECK_ANT_BROADCAST_EXIST) {
        *(uint8_t*)value = ant_broadcast_exist;
    }

    if (evt == SLF_EVT_GET_ANT_BROADCAST) {
        *(uint8_t*)value = sys_ant_broadcast;
    }

    if (evt == SLF_EVT_SET_ANT_BROADCAST) {
        sys_ant_broadcast = *(uint8_t*)value;
        Send_ANT_Broadcast_Setting_ToSG_proto();
    }

    if (evt == SLF_EVT_GET_ANT_LEV_ID) {
        *(uint32_t*)value = sys_ant_lev_id;
    }

    if (evt == SLF_EVT_GET_TIME_ENABLE_FLAG) {
        *(uint8_t*)value = m_ebike->timeInfo.enable;
    }

    // =============== E-Shift =======================
    if (evt == SLF_EVT_CHECK_ESHIFTING_INFO_EXIST) {
        *(uint8_t*)value = sys_eshifting_exist;
    }

    if (evt == SLF_EVT_GET_ESHIFTING_MODEL_ID) {
        memcpy((uint8_t*)value, sys_eshifting_model_name, sizeof(sys_eshifting_model_name));
    }

    if (evt == SLF_EVT_GET_ESHIFTING_FW_VER) {
        memcpy((uint8_t*)value, sys_eshifting_fw_ver, sizeof(sys_eshifting_fw_ver));
    }

    if (evt == SLF_EVT_GET_ESHIFTING_HW_VER) {
        memcpy((uint8_t*)value, sys_eshifting_hw_ver, sizeof(sys_eshifting_hw_ver));
    }

    if (evt == SLF_EVT_GET_ESHIFTING_PSN) {
        memcpy((uint8_t*)value, sys_eshifting_psn, sizeof(sys_eshifting_psn));
    }

    // ============== E-Lock =====================
    if (evt == SLF_EVT_SEND_ELOCK_RELATED_SETTINGS_TO_SG) {
        Send_ELock_Related_Settings_ToSG_proto();
    }

    if (evt == SLF_EVT_SEND_ELOCK_ENTERED_PASSWORD_TO_SG) {

        uint8_t pin_code[4];
        memcpy(pin_code, (uint8_t*)value, sizeof(pin_code));

        Send_Elock_Password_ToSG_proto(pin_code, sizeof(pin_code)); // 發送使用者HMI輸入之PIN給SG20
    }

    if (evt == SLF_EVT_SEND_ELOCK_LOCK_NOW_TO_SG) {
        Send_Lock_CMD_ToSG_proto(); // 發 protobuf 告知SG20 立即上鎖
    }

    if (evt == SLF_EVT_CHECK_ELOCK_EXIST) {
        sys_elock_exist = get_SG_ElockInfo()->Msg.elok_en;
        *(uint8_t*)value = sys_elock_exist;
    }

    // ============== FRONT TPMS =====================
    if (evt == SLF_EVT_CHECK_GIANT_TPMS_FRONT_EXIST) {
        if (get_SG_SensorsTimeStampPage2()->Msg.ft_conn != 0) *(uint8_t*)value = 1; // 0x1ffd8404 P.2 即時更新 Front TPMS 存在與否
        else                                                  *(uint8_t*)value = 0;
    }

    if (evt == SLF_EVT_GET_GIANT_TPMS_FRONT_CONNECTED) {
        sys_giant_front_tpms_connected = get_SG_SensorsTimeStampPage2()->Msg.ft_conn;
        *(uint8_t*)value = sys_giant_front_tpms_connected;
    }

    // ============== REAR TPMS =====================
    if (evt == SLF_EVT_CHECK_GIANT_TPMS_REAR_EXIST) {
        if (get_SG_SensorsTimeStampPage3()->Msg.rt_conn != 0) *(uint8_t*)value = 1;  // 0x1ffd8404 P.3 即時更新 Rear TPMS 存在與否
        else                                                  *(uint8_t*)value = 0;
    }

    if (evt == SLF_EVT_GET_GIANT_TPMS_REAR_CONNECTED) {
        sys_giant_rear_tpms_connected = get_SG_SensorsTimeStampPage3()->Msg.rt_conn;
        *(uint8_t*)value = sys_giant_rear_tpms_connected;
    }

    // ============= Tail Light ==================
    if (evt == SLF_EVT_GET_TailLight_PSN) {
        memcpy((uint8_t*)value, sys_tailLight_psn, sizeof(sys_tailLight_psn));
    }

    if (evt == SLF_EVT_GET_TailLight_HW_VER) {
        memcpy((uint8_t*)value, sys_tailLight_hw_ver, sizeof(sys_tailLight_hw_ver));
    }

    if (evt == SLF_EVT_GET_TailLight_FW_VER) {
        memcpy((uint8_t*)value, sys_tailLight_fw_ver, sizeof(sys_tailLight_fw_ver));
    }

    if (evt == SLF_EVT_GET_TailLight_MODEL_ID) {
        memcpy((uint8_t*)value, sys_tailLight_model_name, sizeof(sys_tailLight_model_name));
    }

    if (evt == SLF_EVT_CHECK_TailLight_INFO_EXIST) {
        *(uint8_t*)value = sys_tailLight_exist;
    }

    // ============= Radar =======================
    if (evt == SLF_EVT_GET_Radar_PSN) {
        memcpy((uint8_t*)value, sys_radar_psn, sizeof(sys_radar_psn));
    }

    if (evt == SLF_EVT_GET_Radar_HW_VER) {
        memcpy((uint8_t*)value, sys_radar_hw_ver, sizeof(sys_radar_hw_ver));
    }

    if (evt == SLF_EVT_GET_Radar_FW_VER) {
        memcpy((uint8_t*)value, sys_radar_fw_ver, sizeof(sys_radar_fw_ver));
    }

    if (evt == SLF_EVT_GET_Radar_MODEL_ID) {
        memcpy((uint8_t*)value, sys_radar_model_name, sizeof(sys_radar_model_name));
    }

    if (evt == SLF_EVT_CHECK_Radar_INFO_EXIST) {
        *(uint8_t*)value = sys_radar_exist;
    }

    // ============= RideDash =======================
    if (evt == SLF_EVT_GET_RideDash_PSN) {
        memcpy((uint8_t*)value, sys_dp_psn, sizeof(sys_dp_psn));
    }

    if (evt == SLF_EVT_GET_RideDash_HW_VER) {
        //uint8_t* hw_ver = get_ridedash_hw_ver();
        //
        //if (hw_ver != NULL) {
        //memcpy((uint8_t*)value, hw_ver, 11);
        //}
        memcpy((uint8_t*)value, sys_dp_hw_ver, sizeof(sys_dp_hw_ver));
    }

    if (evt == SLF_EVT_GET_RideDash_FW_VER) {
        //uint8_t* fw_ver = get_ridedash_fw_ver();
        //
        //if (fw_ver != NULL) {
        //memcpy((uint8_t*)value, fw_ver, 11);
        //}
        memcpy((uint8_t*)value, sys_dp_fw_ver, sizeof(sys_dp_fw_ver));
    }

    if (evt == SLF_EVT_GET_RideDash_MODEL_ID) {
        memcpy((uint8_t*)value, sys_dp_model_name, sizeof(sys_dp_model_name));
    }

    if (evt == SLF_EVT_CHECK_RideDash_EXIST) {
        *(uint8_t*)value = sys_dp_exist;
    }

    // ============ RideControl ============================

    // ------------- 2 Remote Exist -------------------
    if (evt == SLF_EVT_GET_RideControl_2_PSN) {
        memcpy((uint8_t*)value, sys_rm2_psn, sizeof(sys_rm2_psn));
    }

    if (evt == SLF_EVT_GET_RideControl_2_HW_VER) {
        memcpy((uint8_t*)value, sys_rm2_hw_ver, sizeof(sys_rm2_hw_ver));
    }

    if (evt == SLF_EVT_GET_RideControl_2_FW_VER) {
        memcpy((uint8_t*)value, sys_rm2_fw_ver, sizeof(sys_rm2_fw_ver));
    }

    if (evt == SLF_EVT_GET_RideControl_2_MODEL_ID) {
        memcpy((uint8_t*)value, sys_rm2_model_name, sizeof(sys_rm2_model_name));
    }

    if (evt == SLF_EVT_GET_RideControl_1_PSN) {
        memcpy((uint8_t*)value, sys_rm1_psn, sizeof(sys_rm1_psn));
    }

    if (evt == SLF_EVT_GET_RideControl_1_HW_VER) {
        memcpy((uint8_t*)value, sys_rm1_hw_ver, sizeof(sys_rm1_hw_ver));
    }

    if (evt == SLF_EVT_GET_RideControl_1_FW_VER) {
        memcpy((uint8_t*)value, sys_rm1_fw_ver, sizeof(sys_rm1_fw_ver));

    }

    if (evt == SLF_EVT_GET_RideControl_1_MODEL_ID) {
        memcpy((uint8_t*)value, sys_rm1_model_name, sizeof(sys_rm1_model_name));
    }

    // ----------------- Only 1 Remote ------------------------------
    if (evt == SLF_EVT_GET_RideControl_PSN) {
        //memcpy((uint8_t*)value, sys_psn, 16);

        if (sys_rm1_exist == 1 && sys_rm2_exist == 0) {         // Only Remote 1 Exist
            memcpy((uint8_t*)value, sys_rm1_psn, sizeof(sys_rm1_psn));
        } else if (sys_rm1_exist == 0 && sys_rm2_exist == 1) {  // Only Remote 2 Exist
            memcpy((uint8_t*)value, sys_rm2_psn, sizeof(sys_rm2_psn));
        }
    }

    if (evt == SLF_EVT_GET_RideControl_HW_VER) {
        //uint8_t hw_ver[12] = {0};
        //
        //uint8_t  year  = get_device_cfg()->hardware_year;
        //uint8_t  month = get_device_cfg()->hardware_month;
        //uint16_t sn    = get_device_cfg()->hardware_sn;
        //
        //sprintf(hw_ver, "20%02d%02d%05d", year, month, sn);
        //    memcpy((uint8_t*)value, hw_ver, 11);

        if (sys_rm1_exist == 1 && sys_rm2_exist == 0) {         // Only Remote 1 Exist
            memcpy((uint8_t*)value, sys_rm1_hw_ver, sizeof(sys_rm1_hw_ver));
        } else if (sys_rm1_exist == 0 && sys_rm2_exist == 1) {  // Only Remote 2 Exist
            memcpy((uint8_t*)value, sys_rm2_hw_ver, sizeof(sys_rm2_hw_ver));
        }
    }

    if (evt == SLF_EVT_GET_RideControl_FW_VER) {
        //uint8_t fw_ver[12] = {0};
        //
        //uint8_t year  = get_device_cfg()->firmware_year;
        //uint8_t month = get_device_cfg()->firmware_month;
        //uint8_t day   = get_device_cfg()->firmware_day;
        //uint8_t sn    = get_device_cfg()->firmware_sn;
        //
        //sprintf(fw_ver, "20%02d%02d%02d%03d", year, month, day, sn);
        //    memcpy((uint8_t*)value, fw_ver, 11);

        if (sys_rm1_exist == 1 && sys_rm2_exist == 0) {         // Only Remote 1 Exist
            memcpy((uint8_t*)value, sys_rm1_fw_ver, sizeof(sys_rm1_fw_ver));
        } else if (sys_rm1_exist == 0 && sys_rm2_exist == 1) {  // Only Remote 2 Exist
            memcpy((uint8_t*)value, sys_rm2_fw_ver, sizeof(sys_rm2_fw_ver));
        }
    }

    if (evt == SLF_EVT_GET_RideControl_MODEL_ID) {

        if (sys_rm1_exist == 1 && sys_rm2_exist == 0) {         // Only Remote 1 Exist
            memcpy((uint8_t*)value, sys_rm1_model_name, sizeof(sys_rm1_model_name));
        } else if (sys_rm1_exist == 0 && sys_rm2_exist == 1) {  // Only Remote 2 Exist
            memcpy((uint8_t*)value, sys_rm2_model_name, sizeof(sys_rm2_model_name));
        }
    }

    if (evt == SLF_EVT_CHECK_RideControl_COUNT) {
        *(uint8_t*)value = sys_rm_count;
    }

    // ============ Sub EnergyPak ============================
    if (evt == SLF_EVT_GET_SubEnergyPak_PSN) {
        //uint8_t* psn = get_sub_energypak_psn();
        //
        //memcpy((uint8_t*)value, psn, 13);
        memcpy((uint8_t*)value, sys_subEnergypak_psn, sizeof(sys_subEnergypak_psn));
    }

    if (evt == SLF_EVT_GET_SubEnergyPak_HW_VER) {
        //uint8_t* hw_ver = get_sub_energypak_hw_ver();
        //
        //if (hw_ver != NULL) {
        //    memset((uint8_t*)value, 0x0, 7); // 清除 "Unknown" 字串
        //    sprintf((uint8_t*)value, "%02X %02X", hw_ver[0], hw_ver[1]);
        //}
        memcpy((uint8_t*)value, sys_subEnergypak_hw_ver, sizeof(sys_subEnergypak_hw_ver));
    }

    if (evt == SLF_EVT_GET_SubEnergyPak_FW_VER) {
        //uint8_t* fw_ver = get_sub_energypak_fw_ver();
        //
        //if (fw_ver != NULL) {
        //    memset((uint8_t*)value, 0x0, 7); // 清除 "Unknown" 字串
        //    sprintf((uint8_t*)value, "%02X %02X", fw_ver[0], fw_ver[1]);
        //}
        memcpy((uint8_t*)value, sys_subEnergypak_fw_ver, sizeof(sys_subEnergypak_fw_ver));
    }

    if (evt == SLF_EVT_GET_SubEnergyPak_MODEL_ID) {
        memcpy((uint8_t*)value, sys_subEnergypak_model_name, sizeof(sys_subEnergypak_model_name));
    }

    if (evt == SLF_EVT_CHECK_SubEnergyPak_EXIST) { // 確認選單內是否有Sub EnergyPak選項
        *(uint8_t*)value = sys_subEnergypak_exist;
    }

    // ============ EnergyPak ===================
    if (evt == SLF_EVT_GET_EnergyPak_PSN) {
        //uint8_t* psn = get_sub_energypak_psn();
        //
        //memcpy((uint8_t*)value, psn, 13);
        memcpy((uint8_t*)value, sys_energypak_psn, sizeof(sys_energypak_psn));
    }

    if (evt == SLF_EVT_GET_EnergyPak_HW_VER) {
        //uint8_t* hw_ver = get_main_energypak_hw_ver();
        //
        //if (hw_ver != NULL) {
        //    memset((uint8_t*)value, 0x0, 7); // 清除 "Unknown" 字串
        //    sprintf((uint8_t*)value, "%02X %02X", hw_ver[0], hw_ver[1]);
        //}
        memcpy((uint8_t*)value, sys_energypak_hw_ver, sizeof(sys_energypak_hw_ver));
    }

    if (evt == SLF_EVT_GET_EnergyPak_FW_VER) {
        //uint8_t* fw_ver = get_main_energypak_fw_ver();
        //
        //if (fw_ver != NULL) {
        //    memset((uint8_t*)value, 0x0, 7); // 清除 "Unknown" 字串
        //    sprintf((uint8_t*)value, "%02X %02X", fw_ver[0], fw_ver[1]);
        //}
        memcpy((uint8_t*)value, sys_energypak_fw_ver, sizeof(sys_energypak_fw_ver));
    }

    if (evt == SLF_EVT_GET_EnergyPak_MODEL_ID) {
        memcpy((uint8_t*)value, sys_energypak_model_name, sizeof(sys_energypak_model_name));
    }

    if (evt == SLF_EVT_CHECK_EnergyPak_EXIST) { // 確認選單內是否有 EnergyPak選項
        *(uint8_t*)value = sys_energypak_exist;
    }

    // ============ SyncDrive ===================
    if (evt == SLF_EVT_GET_SyncDrive_PSN) {
        //uint32_t psn = get_syncdrive_psn();
        //
        //if (psn != 0xFFF) {
        //    memset((uint8_t*)value, 0x0, 8); // 清除 "Unknown" 字串
        //    sprintf((uint8_t*)value, "%08d", psn);
        //}
        memcpy((uint8_t*)value, sys_syncdrive_psn, sizeof(sys_syncdrive_psn));
    }

    if (evt == SLF_EVT_GET_SyncDrive_HW_VER) {
        //uint8_t* hw_ver = get_syncdrive_hw_ver();
        //
        //if (hw_ver != NULL) {
        //    memset((uint8_t*)value, 0x0, 7); // 清除 "Unknown" 字串
        //    memcpy((uint8_t*)value, hw_ver, 5);
        //}
        memcpy((uint8_t*)value, sys_syncdrive_hw_ver, sizeof(sys_syncdrive_hw_ver));
    }

    if (evt == SLF_EVT_GET_SyncDrive_FW_VER) {
        //uint8_t* fw_ver = get_syncdrive_fw_ver();
        //
        //if (fw_ver != NULL) {
        //    memset((uint8_t*)value, 0x0, 9); // 清除 "Unknown" 字串
        //    memcpy((uint8_t*)value, fw_ver, 9);
        //}
        memcpy((uint8_t*)value, sys_syncdrive_fw_ver, sizeof(sys_syncdrive_fw_ver));
    }

    if (evt == SLF_EVT_GET_SyncDrive_ID) {
        //uint8_t* model_id = get_syncdrive_model_id();
        //
        //if (model_id != NULL) {
        //    memset((uint8_t*)value, 0x0, 8); // 清除 "Unknown" 字串
        //    memcpy((uint8_t*)value, model_id, 4);
        //}
        memcpy((uint8_t*)value, sys_syncdrive_model_name, sizeof(sys_syncdrive_model_name));
    }

    // ============ Smart Gateway ===================
    if (evt == SLF_EVT_GET_SG_MAC_ADDRESS) {
        memcpy((uint8_t*)value, sys_sg_mac, sizeof(sys_sg_mac));
    }

    if (evt == SLF_EVT_GET_SG_PSN) {
        //uint8_t* psn = get_smart_gateway_psn();
        //
        //if (psn != NULL) {
        //    memcpy((uint8_t*)value, psn, 16);
        //}
        memcpy((uint8_t*)value, sys_sg_psn, sizeof(sys_sg_psn));
    }

    if (evt == SLF_EVT_GET_SG_HW_VER) {
        //uint8_t* hw_ver = get_smart_gateway_hw_ver();
        //
        //if (hw_ver != NULL) {
        //    memcpy((uint8_t*)value, hw_ver, 11);
        //}
        memcpy((uint8_t*)value, sys_sg_hw_ver, sizeof(sys_sg_hw_ver));
    }

    if (evt == SLF_EVT_GET_SG_FW_VER) {
        //uint8_t* fw_ver = get_smart_gateway_fw_ver();
        //
        //if (fw_ver != NULL) {
        //    memcpy((uint8_t*)value, fw_ver, 11);
        //}
        memcpy((uint8_t*)value, sys_sg_fw_ver, sizeof(sys_sg_fw_ver));
    }

    if (evt == SLF_EVT_GET_SG_MODEL_ID) {
        memcpy((uint8_t*)value, sys_sg_model_name, sizeof(sys_sg_model_name));
    }

    if (evt == SLF_EVT_GET_BATTERY_LEVEL) {
        *(uint16_t*)value = m_ebike->systemStatus.systemStateOfCharge;
    }

    if (evt == SLF_EVT_GET_SUB_BATTERY_LEVEL) {
        *(uint16_t*)value = battLevel_sub;     // m_ebike->subEnergyPackStatus.relativeStateOfCharge;
    }

    if (evt == SLF_EVT_GET_MAIN_BATTERY_LEVEL) {
        *(uint16_t*)value = battLevel_main;    // m_ebike->energyPackStatus.relativeStateOfCharge;
    }

    if (evt == SLF_EVT_GET_ODO_KM) {
        *(uint32_t*)value = m_ebike->systemStatus.odometer;
    }

    if (evt == SLF_EVT_GET_FRAME_NUMBER) {
        //uint8_t* fn = get_frame_number();
        //
        //if (fn != NULL) {
        //    memcpy((uint8_t*)value, fn, 18);
        //}
        memcpy((uint8_t*)value, sys_frame_number, sizeof(sys_frame_number));
    }

    //xxxxxxxxxxxxxxxxxxxx FRONT xxxxxxxxxxxxxxxxxxxxxxxxx
    if (evt == SLF_EVT_SET_GIANT_TPMS_FRONT_UPPER_LIMIT) {
        giant_front_psi_max = *(uint16_t*)value;
    }

    if (evt == SLF_EVT_GET_GIANT_TPMS_FRONT_UPPER_LIMIT) {
        giant_front_psi_max = get_SG_SensorsTimeStampPage2()->Msg.ft_max;
        *(uint16_t*)value = giant_front_psi_max;
    }

    if (evt == SLF_EVT_SET_GIANT_TPMS_FRONT_LOWER_LIMIT) {
        giant_front_psi_min = *(uint16_t*)value;
    }

    if (evt == SLF_EVT_GET_GIANT_TPMS_FRONT_LOWER_LIMIT) {
        giant_front_psi_min = get_SG_SensorsTimeStampPage2()->Msg.ft_min;
        *(uint16_t*)value = giant_front_psi_min;
    }

    if (evt == SLF_EVT_SET_GIANT_TPMS_FRONT_TO_SG) {
        Send_Giant_Front_Tpms_Setting_ToSG_proto();
    }

    if (evt == SLF_EVT_CHECK_GIANT_TPMS_FRONT_UPPER_LIMIT_EXIST) {
        *(uint8_t*)value = sys_giant_tpms.front.has_psi_max;
    }

    if (evt == SLF_EVT_CHECK_GIANT_TPMS_FRONT_LOWER_LIMIT_EXIST) {
        *(uint8_t*)value = sys_giant_tpms.front.has_psi_min;
    }

    if (evt == SLF_EVT_CHECK_GIANT_TPMS_FRONT_MAC_ID_EXIST) {
        *(uint8_t*)value = (uint8_t)sys_giant_tpms.front.info.has_mac_id;
    }

    if (evt == SLF_EVT_GET_GIANT_TPMS_FRONT_MAC_ID) {
        memcpy((uint8_t*)value, sys_giant_tpms_front_mac_id, sizeof(sys_giant_tpms_front_mac_id));
    }

    if (evt == SLF_EVT_CHECK_GIANT_TPMS_FRONT_PROTOCOL_EXIST) {
        *(uint8_t*)value = (uint8_t)sys_giant_tpms.front.info.has_protocol;
    }

    if (evt == SLF_EVT_GET_GIANT_TPMS_FRONT_PROTOCOL) {
        *(uint8_t*)value = (uint8_t)sys_giant_tpms.front.info.protocol; // 0 No, 1 BLE, 2 ANT
    }
    //xxxxxxxxxxxxxxxxxxxx FRONT xxxxxxxxxxxxxxxxxxxxxxxxx

    //xxxxxxxxxxxxxxxxxxxx REAR xxxxxxxxxxxxxxxxxxxxxxxxxx
    if (evt == SLF_EVT_SET_GIANT_TPMS_REAR_UPPER_LIMIT) {
        giant_rear_psi_max = *(uint16_t*)value;
    }

    if (evt == SLF_EVT_GET_GIANT_TPMS_REAR_UPPER_LIMIT) {
        giant_rear_psi_max = get_SG_SensorsTimeStampPage3()->Msg.rt_max;
        *(uint16_t*)value = giant_rear_psi_max;
    }

    if (evt == SLF_EVT_SET_GIANT_TPMS_REAR_LOWER_LIMIT) {
        giant_rear_psi_min = *(uint16_t*)value;
    }

    if (evt == SLF_EVT_GET_GIANT_TPMS_REAR_LOWER_LIMIT) {
        giant_rear_psi_min = get_SG_SensorsTimeStampPage3()->Msg.rt_min;
        *(uint16_t*)value = giant_rear_psi_min;
    }

    if (evt == SLF_EVT_SET_GIANT_TPMS_REAR_TO_SG) {
        Send_Giant_Rear_Tpms_Setting_ToSG_proto();
    }

    if (evt == SLF_EVT_CHECK_GIANT_TPMS_REAR_UPPER_LIMIT_EXIST) {
        *(uint8_t*)value = sys_giant_tpms.rear.has_psi_max;
    }

    if (evt == SLF_EVT_CHECK_GIANT_TPMS_REAR_LOWER_LIMIT_EXIST) {
        *(uint8_t*)value = sys_giant_tpms.rear.has_psi_min;
    }

    if (evt == SLF_EVT_CHECK_GIANT_TPMS_REAR_MAC_ID_EXIST) {
        *(uint8_t*)value = (uint8_t)sys_giant_tpms.rear.info.has_mac_id;
    }

    if (evt == SLF_EVT_GET_GIANT_TPMS_REAR_MAC_ID) {
        memcpy((uint8_t*)value, sys_giant_tpms_rear_mac_id, sizeof(sys_giant_tpms_rear_mac_id));
    }

    if (evt == SLF_EVT_CHECK_GIANT_TPMS_REAR_PROTOCOL_EXIST) {
        *(uint8_t*)value = (uint8_t)sys_giant_tpms.rear.info.has_protocol;
    }

    if (evt == SLF_EVT_GET_GIANT_TPMS_REAR_PROTOCOL) {
        *(uint8_t*)value = (uint8_t)sys_giant_tpms.rear.info.protocol; // 0 No, 1 BLE, 2 ANT
    }
    //xxxxxxxxxxxxxxxxxxxx REAR xxxxxxxxxxxxxxxxxxxxxxxxxx


    if (evt == SLF_EVT_SET_TPMS_UPPER_LIMIT) {
        psi_max = *(uint16_t*)value;
    }

    if (evt == SLF_EVT_SET_TPMS_LOWER_LIMIT) {
        psi_min = *(uint16_t*)value;
    }

    if (evt == SLF_EVT_GET_TPMS_UPPER_LIMIT) {
        *(uint16_t*)value = psi_max;
    }

    if (evt == SLF_EVT_GET_TPMS_LOWER_LIMIT) {
        *(uint16_t*)value = psi_min;
    }

    if (evt == SLF_EVT_CURRENT_TRIP_DIST) { // 把選單要顯示的 Current trip dist 數值傳回去
        *(uint16_t*)value = m_ebike->ridingData.accumulated.tripDistance;
    }

    if (evt == SLF_EVT_CHECK_Radar_Config_EXIST) { // 確認選單內是否有Radar選項
        *(uint8_t*)value = sys_radar_config_exist;  // (has_radar_config == true) 成立 顯示 選單裡面的Radar選項
    }

    if (evt == SLF_EVT_RESET_TRIP) {
        // 發送 重置 Trip Distance 指令
#if defined(_HMI20_GOMINI_) || defined(_HMI20_DASH2_ )
        SetRemoteButtonCommand(REMOTE_CMD_RESET_TRIP_DISTANCE);
#elif defined(_HMI20_EVO3_)
        SetDisplayCommand(REMOTE_CMD_RESET_TRIP_DISTANCE);
#endif
    }

    if (evt == SLF_EVT_SET_SYSTEM_LANGUAGE) {
        // 發送protobuf給SG做設定
        Send_Language_Setting_ToSG_proto();
    }

    if (evt == SLF_EVT_SET_SYSTEM_UNIT) {
        // 發送protobuf給SG做設定
        Send_Unit_Setting_ToSG_proto();
    }

    if (evt == SLF_EVT_GET_UTC_TIME_FROM_SG) {
        // 取得SG20延展幀帶出的utc zone與timestamp 轉換成 date_year, date_month, date_day, time_hour, time_minute 讓HMI在選單顯示與設定
        get_utc_time_from_SG();
    }

    if (evt == SLF_EVT_SET_UTC_TIME_TO_SG) {
        // 發送protobuf給SG (將HMI設定的日期時間寫回去SG做時間校正)
        Send_UTC_Time_Setting_ToSG_proto();
    }

    if (evt == SLF_EVT_CHECK_BacklightAUTO_EXIST) {
        // 取得目前配置是否支援 自動背光 開/關選項
        *(uint8_t*)value = backlight_auto_exist;
    }

    if (evt == SLF_EVT_CHECK_BrightnessMode_EXIST) {
        // 取得目前配置是否支援 背光模式選項
        *(uint8_t*)value = brightness_mode_exist;
    }

    if (evt == SLF_EVT_GET_BRIGHTNESS_MODE) {
        // 取得目前 背光模式
        *(uint8_t*)value = (uint8_t)brightness_mode;
    }

    if (evt == SLF_EVT_SET_BRIGHTNESS_MODE_TO_SG) {
        // 發送protobuf給SG (設定 背光亮度模式)
        brightness_mode = *(uint8_t*)value;
        Send_Brightness_Mode_Setting_ToSG_proto();
    }

    if (evt == SLF_EVT_SET_BacklightDayMode_TO_SG) {
        // 發送protobuf給SG (設定 白天背光亮度)
        Send_DayMode_Setting_ToSG_proto();
    }

    if (evt == SLF_EVT_SET_BacklightNightMode_TO_SG) {
        // 發送protobuf給SG (設定 夜晚背光亮度)
        Send_NightMode_Setting_ToSG_proto();
    }

    if (evt == SLF_EVT_SET_BacklightAUTO_TO_SG) {
        // 發送protobuf給SG (設定 背光Auto)
        Send_BacklightAuto_Setting_ToSG_proto();
    }

    if (evt == SLF_EVT_SET_RadarConfig_TO_SG) {
        // 發送protobuf給SG (設定 雷達UI、聲音 開/關)
        Send_RadarConfig_Setting_ToSG_proto();
    }

    if (evt == SLF_EVT_SET_RestoreDefault_TO_SG) {
        // 發送protobuf給SG (Setting選單的 Restore default)
        Send_Restore_Default_Setting_ToSG_proto();
    }

    if (evt == SLF_EVT_MENU_EXIT) {

        if (ui == STATE3_FIRST_USE) {
            update_IntegerValue_to_ConfigJSON_By_KEY("Lang", sys_lang);
            update_IntegerValue_to_ConfigJSON_By_KEY("Unit", sys_unit);

            // 清除 First Use 狀態
#if defined(_HMI20_GOMINI_) || defined(_HMI20_DASH2_ )
            SetRemoteButtonCommand(REMOTE_CMD_CLEAR_FIRST_USE);
#elif defined(_HMI20_EVO3_)
            SetDisplayCommand(REMOTE_CMD_CLEAR_FIRST_USE);
#endif
            SET_UI(STATE4_RIDING);
        }

        if (ui == STATE8_MENU) {
            Update_DataScreen();
            update_IntegerValue_to_ConfigJSON_By_KEY("Lang", sys_lang);
            update_IntegerValue_to_ConfigJSON_By_KEY("Unit", sys_unit);

#if defined(_HMI20_GOMINI_) || defined(_HMI20_DASH2_ )
            // 發送離開 MENU 指令
            SetRemoteButtonCommand(REMOTE_CMD_EXIT_MENU_ON_HMI_DEVICE);
#elif defined(_HMI20_EVO3_)
            // ============ EXIT MENU Delay ==============
            // 延遲發送離開 MENU CMD 避免 WalkAssist 誤觸發
            set_exit_menu_delay();
            // ============ EXIT MENU Delay ==============
#endif

        }
    }
}

void error_code_handler(uint8_t node, uint16_t ecode, ErrorTypeEnum err_type, uint8_t exists){

    printf("node:0x%X, ecode:0x%X, err_type:0x%X, exists:%d\n", node, ecode, err_type, exists);

    if (exists == true) {

        PopUp_Event_t evt;
        evt.value = ecode;
        evt.type  = EVT_NULL;

        switch (err_type) {
        case ERR_Speed_Sensor_Warning:
            evt.type = EVT_LV2_SpeedSensor_Warning;
            break;
        //case ERR_Smart_Gateway_Warning:
            //break;
        case ERR_Motor_Overheat:
            evt.type = EVT_LV2_MotorOverheat_Warning;
            break;
        case ERR_RideControl_Warning:
            evt.type = EVT_LV1_RideControl_Warning;
            break;
        case ERR_RideDash_Warning:
            evt.type = EVT_LV1_RideDash_Warning;
            break;
        case ERR_COMM_Warning:
            evt.type = EVT_LV1_Comm_Warning;
            break;
        case ERR_SyncDrive_Warning:
        case ERR_SyncDrive_Error:    // 6A 一樣顯示 Warning
            evt.type = EVT_LV1_SyncDrive_Warning;
            break;
        case ERR_EnergyPak_Warning:
            evt.type = EVT_LV1_Energypak_Warning;
            break;
        case ERR_Light_Warning:
            evt.type = EVT_LV1_Light_Warning;
            break;
        case ERR_E_SHIFT_Warning:
            evt.type = EVT_LV2_EShiftCaut;
            break;
        case ERR_EnergyPak_LowTemp_Warning:
            evt.type = EVT_LV2_EnergypakLowTemperature_Warning;
            break;
        case ERR_EnergyPak_OverHeat_Warning:
            evt.type = EVT_LV2_Energypak_OverHeat_Warning;
            break;
        }

        enqueue_PupEvt(evt);
    }
}

void Load_Brand(){

    char* brand_str = get_StringValue_from_ConfigJSON_By_KEY("Brand");

    printf("Brand : %s\n", brand_str);

    if (strcasecmp(brand_str, "GIANT") == 0) {
        brand_type = 0;
    } else if (strcasecmp(brand_str, "Liv") == 0) {
        brand_type = 1;
    } else if (strcasecmp(brand_str, "momentum") == 0) {
        brand_type = 2;
    } else {
        brand_type = 0;
    }

    // ========= Set "brand_type" to "m_ebike->systemStatus.brandCategory" only during the first boot. ========
    if (pthread_mutex_init(&lock, NULL) != 0) {
        printf("Mutex init failed\n");
    } else {
        pthread_mutex_lock(&lock);
        get_SG_RemoteDisplayDataPage1()->Msg.br_cat = brand_type;
        pthread_mutex_unlock(&lock);

        pthread_mutex_destroy(&lock);
    }
    // ========= Set "brand_type" to "m_ebike->systemStatus.brandCategory" only during the first boot. ========
}

void Brand_Change_Monitor(){

    if (ui > STATE1_WELCOM) { // 開機動畫顯示後 即可判斷 品牌是否被修改
        if (brand_chk != get_SG_RemoteDisplayDataPage1()->Msg.br_cat) {
            brand_chk = get_SG_RemoteDisplayDataPage1()->Msg.br_cat;

            printf("brand_chk = %d\n", brand_chk);

            if (get_SG_RemoteDisplayDataPage1()->Msg.br_cat == 0) {
                update_StringValue_to_ConfigJSON_By_KEY("Brand", "GIANT");
            }
            else if (get_SG_RemoteDisplayDataPage1()->Msg.br_cat == 1) {
                update_StringValue_to_ConfigJSON_By_KEY("Brand", "Liv");
            }
            else if (get_SG_RemoteDisplayDataPage1()->Msg.br_cat == 2) {
                update_StringValue_to_ConfigJSON_By_KEY("Brand", "momentum");
            }
        }
    }
}

#if defined(_HMI20_DASH2_)
void ButtonProcess_RIDING(){

    if (L1_Single_Click == 1) {
        // =============== Assist Level + 1 ====================================
        if (m_ebike->systemStatus.ridingMode == RIDING_MODE_ACTIVE) {
            if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_NULL) {
                SetRemoteButtonCommand(REMOTE_CMD_POWER_ASSIST_MODE_INCREASE);
            }
        }
        // =============== Assist Level + 1 ====================================

        L1_Single_Click = 0;
    }

    if (L2_Single_Click == 1 || rmAir_L2_Single_Click == 1) {
        // L2不管有沒有連接E-Shift 皆為 "Switch Data Page Right功能" , 如果後續有Feedback再修改
        // ===================== Riding Data -> Next Page =========================
        if (m_ebike->systemStatus.ridingMode == RIDING_MODE_ACTIVE) {
            if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_NULL) {
                // eDropper & 左邊 Remote Air存在時, L2 不做任何事情
                if (sys_eDropper_exisit == true && sys_Remote_Air_Left_exisit == true) {
                    // do nothing
                }
                else {
                    // [Riding Data -> Next Page]
                    SetRemoteButtonCommand(REMOTE_CMD_TOGGLE_DISPLAY_DATA);

                    if (Is_Eshft_ui_show()) {   // L2短按 直接離開 E-shift畫面  回到RidingPage
                        set_eshift_show_cnt(0); // 使用者想看騎乘資訊, E-shift畫面顯示結束
                        Eshft_ui_hide();
                    }

                    // Riding Data focus Page +1
                    Rd_FocusNextDataScreen(getDataScreenPageNum(), &focus_page);
                    update_IntegerValue_to_ConfigJSON_By_KEY("Focus Page", focus_page);
                }
            }
        }
        // ===================== Riding Data -> Next Page =========================
        L2_Single_Click       = 0;
        rmAir_L2_Single_Click = 0;
    }

    if (L3_Single_Click == 1) {
        // =============== Assist Level - 1 ====================================
        if (m_ebike->systemStatus.ridingMode == RIDING_MODE_ACTIVE) {
            if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_NULL) {
                SetRemoteButtonCommand(REMOTE_CMD_POWER_ASSIST_MODE_DECREASE);
            }
        }
        // =============== Assist Level - 1 ====================================
        L3_Single_Click = 0;
    }

    if (R3_Single_Click == 1 || rmAir_R3_Single_Click == 1) {
        if (m_ebike->systemStatus.ridingMode == RIDING_MODE_ACTIVE) {
            if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_NULL) {
                // ================= Manual Shift gear -1 ============================================
                if (m_ebike->eShiftingSystem.activity) {
                    if (m_ebike->eShiftingSystem.operationMode == E_SHIFTING_MODE_MANUAL_SHIFTING) {
                        SetRemoteButtonCommand(REMOTE_CMD_SHIFTING_GEARS_DECREASE);
                    }
                }
                // ================= Manual Shift gear -1 ============================================

                else { // No E-shifting   [Riding Data -> Previous Page]
                    SetRemoteButtonCommand(REMOTE_CMD_SWITCH_PREVIOUS_PAGE_DISPLAY);

                    // Riding Data focus Page -1
                    Rd_FocusPrevDataScreen(getDataScreenPageNum(), &focus_page);
                    update_IntegerValue_to_ConfigJSON_By_KEY("Focus Page", focus_page);
                }
            }
        }
        R3_Single_Click       = 0;
        rmAir_R3_Single_Click = 0;
    }

    if (R1_Single_Click == 1 || rmAir_R1_Single_Click == 1) {
        if (m_ebike->systemStatus.ridingMode == RIDING_MODE_ACTIVE) {
            if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_NULL) {
                // ================= Manual Shift gear +1 ============================================
                if (m_ebike->eShiftingSystem.activity) {
                    if (m_ebike->eShiftingSystem.operationMode == E_SHIFTING_MODE_MANUAL_SHIFTING) {
                        SetRemoteButtonCommand(REMOTE_CMD_SHIFTING_GEARS_INCREASE);
                    }
                }
                // ================= Manual Shift gear +1 ============================================

                else { // No E-shifting  [Riding Data -> Next Page]
                    SetRemoteButtonCommand(REMOTE_CMD_TOGGLE_DISPLAY_DATA);

                    // Riding Data focus Page +1
                    Rd_FocusNextDataScreen(getDataScreenPageNum(), &focus_page);
                    update_IntegerValue_to_ConfigJSON_By_KEY("Focus Page", focus_page);
                }
            }
        }
        R1_Single_Click       = 0;
        rmAir_R1_Single_Click = 0;
    }

    if (PWR_Single_Click == 1) {
        if (m_ebike->systemStatus.ridingMode == RIDING_MODE_ACTIVE) {
            if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_NULL) {

                // eDropper & 左邊 Remote Air存在時, PWR短按  開關燈 -> 循環切頁
                if (sys_eDropper_exisit == true && sys_Remote_Air_Left_exisit == true) {
                    // Riding Data focus Page +1
                    Rd_FocusNextDataScreen(getDataScreenPageNum(), &focus_page);
                    update_IntegerValue_to_ConfigJSON_By_KEY("Focus Page", focus_page);
                }
                else {
                    // =================== Toggle Light State ====================================
                    SetRemoteButtonCommand(REMOTE_CMD_TOGGLE_LIGHT_STATE);
                    // =================== Toggle Light State ====================================
                }
            }
        }
        PWR_Single_Click = 0;
    }

    if (R1_R3_Combo_Click == 1) {
        if (m_ebike->systemStatus.ridingMode == RIDING_MODE_ACTIVE) {
            if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_NULL) {
                // ================= Switch Shift Mode Auto/Manual ======================
                if (m_ebike->eShiftingSystem.activity) {
                    SetRemoteButtonCommand(REMOTE_CMD_MANUAL_AUTO_SWITCHING_CYCLE_UP);
                }
                // ================= Switch Shift Mode Auto/Manual ======================
            }
        }
        R1_R3_Combo_Click = 0;
    }

    if (L1_L3_Combo_Click == 1) {
        if (m_ebike->systemStatus.ridingMode == RIDING_MODE_ACTIVE) {
            if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_NULL) {
                // ============ Enter Menu on HMI device ===================
                SetRemoteButtonCommand(REMOTE_CMD_ENTER_MENU_ON_HMI_DEVICE);
                // ============ Enter Menu on HMI device ===================
            }
        }
        L1_L3_Combo_Click = 0;
    }

    if (L2_Double_Click == 1) {
        if (m_ebike->systemStatus.ridingMode == RIDING_MODE_ACTIVE) {
            if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_NULL) {
                // ================= [Riding Data -> Next Page] ==================================
                if (m_ebike->eShiftingSystem.activity) {
                    SetRemoteButtonCommand(REMOTE_CMD_TOGGLE_DISPLAY_DATA);

                    // Riding Data focus Page +1
                    if (Is_Rd_ui_show()) {
                        Rd_FocusNextDataScreen(getDataScreenPageNum(), &focus_page);
                        update_IntegerValue_to_ConfigJSON_By_KEY("Focus Page", focus_page);
                    }
                }
                // ================= [Riding Data -> Next Page] ==================================
            }
        }
        L2_Double_Click = 0;
    }

}
#endif

#if defined(_HMI20_GOMINI_)
void ButtonProcess_RIDING(){

    if (L1_Single_Click == 1) {
        // =============== Assist Level + 1 ====================================
        if (m_ebike->systemStatus.ridingMode == RIDING_MODE_ACTIVE) {
            if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_NULL) {
                SetRemoteButtonCommand(REMOTE_CMD_POWER_ASSIST_MODE_INCREASE);
            }
        }
        // =============== Assist Level + 1 ====================================

        L1_Single_Click = 0;
    }

    if (L2_Single_Click == 1 || rmAir_L2_Single_Click == 1) {
        // L2不管有沒有連接E-Shift 皆為 "Switch Data Page Right功能" , 如果後續有Feedback再修改
        // ===================== Riding Data -> Next Page =========================
        if (m_ebike->systemStatus.ridingMode == RIDING_MODE_ACTIVE) {
            if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_NULL) {
                // eDropper & 左邊 Remote Air存在時, L2 不做任何事情
                if (sys_eDropper_exisit == true && sys_Remote_Air_Left_exisit == true) {
                    // do nothing
                }
                else {
                    // [Riding Data -> Next Page]
                    SetRemoteButtonCommand(REMOTE_CMD_TOGGLE_DISPLAY_DATA);

                    if (Is_Eshft_ui_show()) {   // L2短按 直接離開 E-shift畫面  回到RidingPage
                        set_eshift_show_cnt(0); // 使用者想看騎乘資訊, E-shift畫面顯示結束
                        Eshft_ui_hide();
                    }

                    // Riding Data focus Page +1
                    Rd_FocusNextDataScreen(getDataScreenPageNum(), &focus_page);
                    update_IntegerValue_to_ConfigJSON_By_KEY("Focus Page", focus_page);
                }
            }
        }
        // ===================== Riding Data -> Next Page =========================
        L2_Single_Click       = 0;
        rmAir_L2_Single_Click = 0;
    }

    if (L3_Single_Click == 1) {
        // =============== Assist Level - 1 ====================================
        if (m_ebike->systemStatus.ridingMode == RIDING_MODE_ACTIVE) {
            if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_NULL) {
                SetRemoteButtonCommand(REMOTE_CMD_POWER_ASSIST_MODE_DECREASE);
            }
        }
        // =============== Assist Level - 1 ====================================
        L3_Single_Click = 0;
    }

    if (R1_Single_Click == 1 || rmAir_R1_Single_Click == 1) {
        if (m_ebike->systemStatus.ridingMode == RIDING_MODE_ACTIVE) {
            if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_NULL) {
                // ================= Manual Shift gear -1 ============================================
                if (m_ebike->eShiftingSystem.activity) {
                    if (m_ebike->eShiftingSystem.operationMode == E_SHIFTING_MODE_MANUAL_SHIFTING) {
                        SetRemoteButtonCommand(REMOTE_CMD_SHIFTING_GEARS_DECREASE);
                    }
                }
                // ================= Manual Shift gear -1 ============================================

                else { // No E-shifting  [Riding Data -> Next Page]
                    SetRemoteButtonCommand(REMOTE_CMD_TOGGLE_DISPLAY_DATA);

                    // Riding Data focus Page +1
                    Rd_FocusNextDataScreen(getDataScreenPageNum(), &focus_page);
                    update_IntegerValue_to_ConfigJSON_By_KEY("Focus Page", focus_page);
                }
            }
        }
        R1_Single_Click       = 0;
        rmAir_R1_Single_Click = 0;
    }

    if (R2_Single_Click == 1) {
        // =================== Auto Assist ===================================
        //if (m_ebike->systemStatus.ridingMode == RIDING_MODE_ACTIVE) {
        //    if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_NULL) {
        //        SetRemoteButtonCommand(REMOTE_CMD_SMART_ASSIST);
        //    }
        //}
        // =================== Auto Assist ===================================
        R2_Single_Click = 0;
    }

    if (R3_Single_Click == 1 || rmAir_R3_Single_Click == 1) {
        if (m_ebike->systemStatus.ridingMode == RIDING_MODE_ACTIVE) {
            if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_NULL) {
                // ================= Manual Shift gear +1 ============================================
                if (m_ebike->eShiftingSystem.activity) {
                    if (m_ebike->eShiftingSystem.operationMode == E_SHIFTING_MODE_MANUAL_SHIFTING) {
                        SetRemoteButtonCommand(REMOTE_CMD_SHIFTING_GEARS_INCREASE);
                    }
                }
                // ================= Manual Shift gear +1 ============================================

                else { // No E-shifting   [Riding Data -> Previous Page]
                    SetRemoteButtonCommand(REMOTE_CMD_SWITCH_PREVIOUS_PAGE_DISPLAY);

                    // Riding Data focus Page -1
                    Rd_FocusPrevDataScreen(getDataScreenPageNum(), &focus_page);
                    update_IntegerValue_to_ConfigJSON_By_KEY("Focus Page", focus_page);
                }
            }
        }
        R3_Single_Click       = 0;
        rmAir_R3_Single_Click = 0;
    }

    if (PWR_Single_Click == 1) {
        if (m_ebike->systemStatus.ridingMode == RIDING_MODE_ACTIVE) {
            if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_NULL) {
                // eDropper & 左邊 Remote Air存在時, PWR短按  開關燈 -> 循環切頁
                if (sys_eDropper_exisit == true && sys_Remote_Air_Left_exisit == true) {
                    // Riding Data focus Page +1
                    Rd_FocusNextDataScreen(getDataScreenPageNum(), &focus_page);
                    update_IntegerValue_to_ConfigJSON_By_KEY("Focus Page", focus_page);
                }
                else {
                    // =================== Toggle Light State ====================================
                    SetRemoteButtonCommand(REMOTE_CMD_TOGGLE_LIGHT_STATE);
                    // =================== Toggle Light State ====================================
                }
            }
        }
        PWR_Single_Click = 0;
    }

    if (R1_R3_Combo_Click == 1) {
        if (m_ebike->systemStatus.ridingMode == RIDING_MODE_ACTIVE) {
            if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_NULL) {
                // ================= Switch Shift Mode Auto/Manual ======================
                if (m_ebike->eShiftingSystem.activity) {
                    SetRemoteButtonCommand(REMOTE_CMD_MANUAL_AUTO_SWITCHING_CYCLE_UP);
                }
                // ================= Switch Shift Mode Auto/Manual ======================
            }
        }
        R1_R3_Combo_Click = 0;
    }

    if (L1_L3_Combo_Click == 1) {
        if (m_ebike->systemStatus.ridingMode == RIDING_MODE_ACTIVE) {
            if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_NULL) {
                // ============ Enter Menu on HMI device ===================
                SetRemoteButtonCommand(REMOTE_CMD_ENTER_MENU_ON_HMI_DEVICE);
                // ============ Enter Menu on HMI device ===================
            }
        }
        L1_L3_Combo_Click = 0;
    }

    if (L2_Double_Click == 1) {
        if (m_ebike->systemStatus.ridingMode == RIDING_MODE_ACTIVE) {
            if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_NULL) {
                // ================= [Riding Data -> Next Page] ==================================
                if (m_ebike->eShiftingSystem.activity) {
                    SetRemoteButtonCommand(REMOTE_CMD_TOGGLE_DISPLAY_DATA);

                    // Riding Data focus Page +1
                    if (Is_Rd_ui_show()) {
                        Rd_FocusNextDataScreen(getDataScreenPageNum(), &focus_page);
                        update_IntegerValue_to_ConfigJSON_By_KEY("Focus Page", focus_page);
                    }
                }
                // ================= [Riding Data -> Next Page] ==================================
            }
        }
        L2_Double_Click = 0;
    }

}
#endif

#if defined(_HMI20_EVO3_)
void ButtonProcess_RIDING(){

    if (L1_Single_Click == 1) {
        // =============== Assist Level + 1 ====================================
        if (m_ebike->systemStatus.ridingMode == RIDING_MODE_ACTIVE) {
            if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_NULL) {
                //SetRemoteButtonCommand(REMOTE_CMD_POWER_ASSIST_MODE_INCREASE);
            }
        }
        // =============== Assist Level + 1 ====================================

        L1_Single_Click = 0;
    }

    if (L2_Single_Click == 1  || rmAir_L2_Single_Click == 1) {
        // ========================= Enter Walk Assist Mode =================================================
        if (m_ebike->systemStatus.ridingMode == RIDING_MODE_ACTIVE) {
            if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_NULL) {
                // eDropper & 左邊 Remote Air存在時, L2 不做任何事情
                if (sys_eDropper_exisit == true && sys_Remote_Air_Left_exisit == true) {
                    // do nothing
                }
                else {
                    //if (Get_WalkAssistFailFlag() == 0) SetRemoteButtonCommand(REMOTE_CMD_ENTER_WALK_ASSIST_MODE);

                    if (Is_Eshft_ui_show()) {   // L2短按 直接離開 E-shift畫面  回到RidingPage
                        set_eshift_show_cnt(0); // 使用者想看騎乘資訊, E-shift畫面顯示結束
                        Eshft_ui_hide();
                    }

                    // Riding Data focus Page +1
                    Rd_FocusNextDataScreen(getDataScreenPageNum(), &focus_page);
                    update_IntegerValue_to_ConfigJSON_By_KEY("Focus Page", focus_page);
                }
            }
        }
        // ========================= Enter Walk Assist Mode =================================================
        L2_Single_Click       = 0;
        rmAir_L2_Single_Click = 0;
    }

    if (L3_Single_Click == 1) {
        // =============== Assist Level - 1 ====================================
        if (m_ebike->systemStatus.ridingMode == RIDING_MODE_ACTIVE) {
            if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_NULL) {
                //SetRemoteButtonCommand(REMOTE_CMD_POWER_ASSIST_MODE_DECREASE);
            }
        }
        // =============== Assist Level - 1 ====================================
        L3_Single_Click = 0;
    }

    if (R1_Single_Click == 1  || rmAir_R1_Single_Click == 1) {
        if (m_ebike->systemStatus.ridingMode == RIDING_MODE_ACTIVE) {
            if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_NULL) {
                // ================= Manual Shift gear +1 ============================================
                if (m_ebike->eShiftingSystem.activity) {
                    if (m_ebike->eShiftingSystem.operationMode == E_SHIFTING_MODE_MANUAL_SHIFTING) {
                        //SetRemoteButtonCommand(REMOTE_CMD_SHIFTING_GEARS_DECREASE);
                    }
                }
                // ================= Manual Shift gear +1 ============================================

                else { // No E-shifting   [Riding Data -> Previous Page]
                    //SetRemoteButtonCommand(REMOTE_CMD_SWITCH_PREVIOUS_PAGE_DISPLAY);

                    // Riding Data focus Page +1
                    Rd_FocusNextDataScreen(getDataScreenPageNum(), &focus_page);
                    update_IntegerValue_to_ConfigJSON_By_KEY("Focus Page", focus_page);
                }
            }
        }
        R1_Single_Click       = 0;
        rmAir_R1_Single_Click = 0;
    }

    if (R2_Single_Click == 1) {
        // =================== Auto Assist ===================================
        if (m_ebike->systemStatus.ridingMode == RIDING_MODE_ACTIVE) {
            if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_NULL) {
                //SetRemoteButtonCommand(REMOTE_CMD_SMART_ASSIST);
            }
        }
        // =================== Auto Assist ===================================
        R2_Single_Click = 0;
    }

    if (R3_Single_Click == 1 || rmAir_R3_Single_Click == 1) {
        if (m_ebike->systemStatus.ridingMode == RIDING_MODE_ACTIVE) {
            if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_NULL) {
                // ================= Manual Shift gear -1 ============================================
                if (m_ebike->eShiftingSystem.activity) {
                    if (m_ebike->eShiftingSystem.operationMode == E_SHIFTING_MODE_MANUAL_SHIFTING) {
                        //SetRemoteButtonCommand(REMOTE_CMD_SHIFTING_GEARS_INCREASE);
                    }
                }
                // ================= Manual Shift gear -1 ============================================

                else { // No E-shifting  [Riding Data -> Next Page]
                    //SetRemoteButtonCommand(REMOTE_CMD_TOGGLE_DISPLAY_DATA);

                    // Riding Data focus Page -1
                    Rd_FocusPrevDataScreen(getDataScreenPageNum(), &focus_page);
                    update_IntegerValue_to_ConfigJSON_By_KEY("Focus Page", focus_page);
                }
            }
        }
        R3_Single_Click       = 0;
        rmAir_R3_Single_Click = 0;
    }

    if (PWR_Single_Click == 1) {
        if (m_ebike->systemStatus.ridingMode == RIDING_MODE_ACTIVE) {
            if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_NULL) {
                // =================== Toggle Light State ====================================
                //SetRemoteButtonCommand(REMOTE_CMD_TOGGLE_LIGHT_STATE);
                // =================== Toggle Light State ====================================
            }
        }
        PWR_Single_Click = 0;
    }

    if (R1_R3_Combo_Click == 1) {
        if (m_ebike->systemStatus.ridingMode == RIDING_MODE_ACTIVE) {
            if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_NULL) {
                // ================= Switch Shift Mode Auto/Manual ======================
                if (m_ebike->eShiftingSystem.activity) {
                    //SetRemoteButtonCommand(REMOTE_CMD_MANUAL_AUTO_SWITCHING_CYCLE_UP);
                }
                // ================= Switch Shift Mode Auto/Manual ======================
            }
        }
        R1_R3_Combo_Click = 0;
    }

    if (L1_L3_Combo_Click == 1) {
        if (m_ebike->systemStatus.ridingMode == RIDING_MODE_ACTIVE) {
            if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_NULL) {
                // ============ Enter Menu on HMI device ===================
                //SetRemoteButtonCommand(REMOTE_CMD_ENTER_MENU_ON_HMI_DEVICE);
                // ============ Enter Menu on HMI device ===================
            }
        }
        L1_L3_Combo_Click = 0;
    }

    if (L2_Double_Click == 1) {
        if (m_ebike->systemStatus.ridingMode == RIDING_MODE_ACTIVE) {
            if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_NULL) {
                // ================= [Riding Data -> Next Page] ==================================
                if (m_ebike->eShiftingSystem.activity) {
                    //SetRemoteButtonCommand(REMOTE_CMD_TOGGLE_DISPLAY_DATA);

                    // Riding Data focus Page +1
                    if (Is_Rd_ui_show()) {
                        Rd_FocusNextDataScreen(getDataScreenPageNum(), &focus_page);
                        update_IntegerValue_to_ConfigJSON_By_KEY("Focus Page", focus_page);
                    }
                }
                // ================= [Riding Data -> Next Page] ==================================
            }
        }
        L2_Double_Click = 0;
    }

}
#endif

void ButtonProcess_POPUP(){

    if (get_CurrentPupEvt()->type == EVT_LV1_FMN_Function_Disable_Check ) {
        if (PWR_Single_Click == 1) {
            Pup_Exit();
            // Paired [Enable] --> [Disable]
            if (get_SG_EbikeMode()->Msg.fmn_ps == 0x4 || get_SG_EbikeMode()->Msg.fmn_ps == 0x6) {
#if defined(_HMI20_GOMINI_) || defined(_HMI20_DASH2_ )
                SetRemoteButtonCommand(REMOTE_CMD_DISABLE_ENABLE_FIND_MY_NETWORK);
#elif defined(_HMI20_EVO3_)
                SetDisplayCommand(REMOTE_CMD_DISABLE_ENABLE_FIND_MY_NETWORK);
#endif
            }
        }
    } else if (get_CurrentPupEvt()->type == EVT_LV1_FMN_Function_Enable_Check) {
        if (PWR_Single_Click == 1) {
            Pup_Exit();
            // Paired [Disable] --> [Enable]
            if (get_SG_EbikeMode()->Msg.fmn_ps == 0x5) {
#if defined(_HMI20_GOMINI_) || defined(_HMI20_DASH2_ )
                SetRemoteButtonCommand(REMOTE_CMD_DISABLE_ENABLE_FIND_MY_NETWORK);
#elif defined(_HMI20_EVO3_)
                SetDisplayCommand(REMOTE_CMD_DISABLE_ENABLE_FIND_MY_NETWORK);
#endif
            }
        }
    } else if (get_CurrentPupEvt()->type == EVT_LV1_FMN_Reset_Success_Check) {
        if (PWR_Single_Click == 1) {
            Pup_Exit();
            // Paired --> Unpaired
            if (get_SG_EbikeMode()->Msg.fmn_ps == 0x4 || get_SG_EbikeMode()->Msg.fmn_ps == 0x6) {
#if defined(_HMI20_GOMINI_) || defined(_HMI20_DASH2_ )
                SetRemoteButtonCommand(REMOTE_CMD_FACTORY_RESET);
#elif defined(_HMI20_EVO3_)
                SetDisplayCommand(REMOTE_CMD_FACTORY_RESET);
#endif
            }
        }
    } else {
        if (L1_Single_Click == 1 || L2_Single_Click == 1 || L3_Single_Click == 1 || R1_Single_Click == 1 || R2_Single_Click == 1 || R3_Single_Click == 1 || PWR_Single_Click == 1 ||
           rmAir_L1_Single_Click == 1 || rmAir_L2_Single_Click == 1 || rmAir_L3_Single_Click == 1 ||
           rmAir_R1_Single_Click == 1 || rmAir_R2_Single_Click == 1 || rmAir_R3_Single_Click == 1 ) {

            Pup_Exit();
        }
    }
}

void Load_Language(){

    int lang = get_IntegerValue_from_ConfigJSON_By_KEY("Lang");

    if (lang == -1) {
        sys_lang = LANG_EN;
        update_IntegerValue_to_ConfigJSON_By_KEY("Lang", sys_lang);
    } else {
        sys_lang = lang;
    }

    // ========= Set "sys_lang" to "m_ebike->systemStatus.displayLanguage" only during the first boot. ========
    if (pthread_mutex_init(&lock, NULL) != 0) {
        printf("Mutex init failed\n");
    } else {
        pthread_mutex_lock(&lock);
        get_SG_RemoteDisplayDataPage1()->Msg.d_lang = to_d_lang(sys_lang);
        pthread_mutex_unlock(&lock);

        pthread_mutex_destroy(&lock);
    }
    // ========= Set "sys_lang" to "m_ebike->systemStatus.displayLanguage" only during the first boot. ========

}

static uint8_t d_lang_chk = 0xFF;

void Language_Change_Monitor(){

    if (ui > STATE1_WELCOM) { // 開機動畫顯示後 即可判斷 語言是否被修改
        if (ui != STATE3_FIRST_USE && ui != STATE8_MENU) { // 選單正在設定中就不去判斷SG丟出來的參數
            if (d_lang_chk != get_SG_RemoteDisplayDataPage1()->Msg.d_lang) {
                d_lang_chk = get_SG_RemoteDisplayDataPage1()->Msg.d_lang;

                sys_lang = to_sys_lang(d_lang_chk);

                printf("d_lang_chk = %d\n", d_lang_chk);

                update_IntegerValue_to_ConfigJSON_By_KEY("Lang", sys_lang);
            }
        }
    }
}

void Load_Unit(){

    int unit = get_IntegerValue_from_ConfigJSON_By_KEY("Unit");

    if (unit == -1) {
        sys_unit = 0; // 0:Metric  1:Imperial
        update_IntegerValue_to_ConfigJSON_By_KEY("Unit", sys_unit);
    } else {
        sys_unit = unit;
    }

    // ========= Set "sys_unit" to "m_ebike->systemStatus.unitSystem" only during the first boot. ========
    if (pthread_mutex_init(&lock, NULL) != 0) {
        printf("Mutex init failed\n");
    } else {
        pthread_mutex_lock(&lock);
        get_SG_RemoteDisplayDataPage1()->Msg.u_sys = sys_unit;
        pthread_mutex_unlock(&lock);

        pthread_mutex_destroy(&lock);
    }
    // ========= Set "sys_unit" to "m_ebike->systemStatus.unitSystem" only during the first boot. ========
}

static uint8_t sys_unit_chk = 0xFF;

void Unit_Change_Monitor(){

    if (ui > STATE1_WELCOM) { // 開機動畫顯示後 即可判斷 單位是否被修改
        if (ui != STATE3_FIRST_USE && ui != STATE8_MENU) { // 選單正在設定中就不去判斷SG丟出來的參數
            if (sys_unit_chk != get_SG_RemoteDisplayDataPage1()->Msg.u_sys) {
                sys_unit_chk = get_SG_RemoteDisplayDataPage1()->Msg.u_sys;

                sys_unit = sys_unit_chk;

                printf("sys_unit_chk = %d\n", sys_unit_chk);

                update_IntegerValue_to_ConfigJSON_By_KEY("Unit", sys_unit);
            }
        }
    }
}

void Update_DataScreen(){
    // ============================ data screen =======================================
    uint8_t* dataScreen_rawdata = get_DataScreen_rawdata();
    update_StringValue_to_ConfigJSON_By_KEY("Data Screen", (char*)dataScreen_rawdata);
    // ============================ data screen =======================================
}

void Load_DataScreen(){

    uint8_t* rawdata = (uint8_t*)get_StringValue_from_ConfigJSON_By_KEY("Data Screen");
    if (strcasecmp(rawdata, "NULL") != 0) {
        rawdata_to_DataScreen(rawdata);
    } else {  // 如果是 NULL 就寫預設值進去
        Update_DataScreen();
    }
}

void Load_FocusPage(){

    focus_page = get_IntegerValue_from_ConfigJSON_By_KEY("Focus Page");
    if (focus_page == 0xFF) {  // 如果是 (-1) 0xFF 就寫預設值 0 進去
        focus_page = 0; 
        update_IntegerValue_to_ConfigJSON_By_KEY("Focus Page", focus_page);
    }
}

// ================================= Radar Config =============================================
void Load_RadarConfig(){

    if (is_key_in_ConfigJSON("Radar_Alarm_Func") == 1) { // 如果已經存在,直接讀取
        sys_radar_alarm_func  = get_BooleanValue_from_ConfigJSON_By_KEY("Radar_Alarm_Func");
    } else {
        // 不存在, 寫入預設值
        sys_radar_alarm_func = 1;
        update_BooleanValue_to_ConfigJSON_By_KEY("Radar_Alarm_Func", sys_radar_alarm_func);
    }

    if (is_key_in_ConfigJSON("Radar_Alarm_Beep") == 1) { // 如果已經存在,直接讀取
        sys_radar_alarm_sound = get_BooleanValue_from_ConfigJSON_By_KEY("Radar_Alarm_Beep");
    } else {
        // 不存在, 寫入預設值
        sys_radar_alarm_sound = 1;
        update_BooleanValue_to_ConfigJSON_By_KEY("Radar_Alarm_Beep", sys_radar_alarm_sound);
    }

}

void RadarConfig_Change_Monitor(){

    static uint8_t sys_radar_alarm_func_chk;
    static uint8_t sys_radar_alarm_sound_chk;

    if (sys_radar_alarm_func_chk != sys_radar_alarm_func) {
        sys_radar_alarm_func_chk = sys_radar_alarm_func;
        update_BooleanValue_to_ConfigJSON_By_KEY("Radar_Alarm_Func", sys_radar_alarm_func);
    }

    if (sys_radar_alarm_sound_chk != sys_radar_alarm_sound) {
        sys_radar_alarm_sound_chk = sys_radar_alarm_sound;
        update_BooleanValue_to_ConfigJSON_By_KEY("Radar_Alarm_Beep", sys_radar_alarm_sound);
    }

}
// ================================= Radar Config =============================================

// ========================= PSN Write ========================================
static uint8_t psn_storage_flag = 0;

// 此 handler 為 canbus_driver thread 發出來的 Callback
static void psn_storage_hanlder(char* psn){

    // 將 canbus_driver 收到的 PSN 複製給 sys_psn
    memcpy(sys_psn, psn, 16);
    psn_storage_flag = 1;
}

void PSN_Storage_Monitor(){

    if (ui > STATE1_WELCOM) {

        if (psn_storage_flag == 1) {
            update_StringValue_to_ConfigJSON2_By_KEY("PSN", (char*)sys_psn);

            // 設置 PSN 資訊 (CANBUS)
            DevicePSNConfigurator(sys_psn);
            psn_storage_flag = 0;
        }
    }
}

void Load_PSN(){

    // 從 ConfigJSON2 讀出 PSN
    char* psn_read = get_StringValue_from_ConfigJSON2_By_KEY("PSN");

    if (strcmp(psn_read, "NULL") == 0) {
        update_StringValue_to_ConfigJSON2_By_KEY("PSN", (char*)sys_psn); // 寫Unknown
    } else {
        memcpy(sys_psn, psn_read, 16); // ConfigJSON2 儲存的PSN 複製給 sys_psn
    }

    // 設置 PSN 資訊 (CANBUS)
    DevicePSNConfigurator(sys_psn);
}
// ========================= PSN Write ========================================

// ==================== Image_Update ====================
static uint8_t image_update_flag = 0;

static void image_update_handler(){
    // 接收 canbus_driver.c 圖檔更新事件
    if (image_update_flag == 0) image_update_flag = 1;
}

void Image_Update_Monitor(){

    if (image_update_flag == 1) {
        image_update_flag = 0;

        // 圖檔更新事件觸發後 立即確認更新後之外部圖檔版本
        check_external_image_version();
    }
}
// ==================== Image_Update ====================

// ====================== Font_Update =============================
static uint8_t font_update_flag = 0;

static void font_update_handler(){
    // 接收 canbus_driver.c 字型更新事件
    if (font_update_flag == 0) font_update_flag = 1;
}

void Font_Update_Monitor(){

    if (font_update_flag == 1) {
        font_update_flag = 0;

        // 字型更新事件觸發後 立即載入新字型
        Load_External_Font();
    }
}
// ====================== Font_Update =============================

#if defined(_HMI20_GOMINI_)
// ============================= ALS k_factor ===================================================
void Load_ALS_K_Factor(){

    // 從 ConfigJSON2 讀出 k_factor
    char* k_factor_bytes = get_StringValue_from_ConfigJSON2_By_KEY("k_factor");

    if (strcmp(k_factor_bytes, "NULL") == 0) {

        // 將 float 轉成 4bytes rawdata
        uint8_t bytes[4];
        memcpy(bytes, &k_factor, sizeof(k_factor));

        // 4bytes rawdata 轉成 hex_string(ASCII)
        char hex_string[10];
        uint8_to_hex_string(bytes, 4, hex_string);

        // 寫入 Flash
        update_StringValue_to_ConfigJSON2_By_KEY("k_factor", (char*)hex_string);

    } else {
        uint8_t bytes[4];

        // hex_string(ASCII) 轉成  4bytes rawdata
        hex_string_to_uint8((const char*)k_factor_bytes, bytes, 4);

        // 將 4bytes rawdata  轉成 float
        memcpy(&k_factor, bytes, sizeof(k_factor)); // 讀取 ConfigJSON2 儲存的 k_factor 
    }
}
// ============================= ALS k_factor ===================================================
#endif

// ============================= PTC HW_VER ===================================================
void Load_PTC_HW_VER(){

    // 從 ConfigJSON2 讀出 HW_VER
    char* ptc_hw_ver = get_StringValue_from_ConfigJSON2_By_KEY("HW_VER");

    if (strcmp(ptc_hw_ver, "NULL") == 0) {

        // 3bytes rawdata 轉成 hex_string(ASCII)
        char hex_string[10];
        uint8_to_hex_string(ptc_fw_ver, 3, hex_string);
        
        // 寫入 Flash
        update_StringValue_to_ConfigJSON2_By_KEY("HW_VER", (char*)hex_string);

    } else {
        uint8_t bytes[3];

        // hex_string(ASCII) 轉成  3bytes rawdata
        hex_string_to_uint8((const char*)ptc_hw_ver, bytes, 3);

        ptc_fw_ver[0] = bytes[0]; // 年
        ptc_fw_ver[1] = bytes[1]; // 月
        ptc_fw_ver[2] = bytes[2]; // SN
    }
}
// ============================= PTC HW_VER ===================================================

// ======================== Device Error ===============================
void Device_Error_Monitor(){

    if (get_font_error() == 1 || get_image_error() == 1) {
#if defined(_HMI20_GOMINI_) || defined(_HMI20_DASH2_ )
        DeviceErrorStatusConfiguration(ERR_RemoteFirmwareUpdateFailure);
#elif defined(_HMI20_EVO3_)
        DeviceErrorStatusConfiguration(ERR_DisplayFirmwareUpdateFailure);
#endif
    }
}
// ======================== Device Error ===============================

// ========================= Radar Layer ==============================
static UIRadarData_t radar;

void UI_RadarData_Process(){

    if (start_up == 1) {

        // SG在Riding Mode 且 SG命令Radar後方物體偵測功能 = ON
        if (m_ebike->systemStatus.ridingMode == 1 && get_SG_RadarTailLightInfo()->Msg.radar_en == 1) {
            if (ui == STATE4_RIDING || ui == STATE7_POP_UP || ui == STATE13_ESHIFT) {
                // HMI 選單內的 Alarm function 開關 = ON
                if (sys_radar_alarm_func == 1) {
                    radar.visible = true;
                } else {
                    radar.visible = false;
                }
            } else {
                radar.visible = false;
            }
        } else {
            radar.visible = false;
        }
    }

    // 將Radar在CAN通訊上傳輸的後方物體資訊 輸入Radar UI結構
    for (int i = 0; i < 8; i++) {
    
        if      (get_Radar_RearObjectInfo(i)->Msg.alarm_lv == 1) radar.obj[i].alarm_lvl = 1;
        else if (get_Radar_RearObjectInfo(i)->Msg.alarm_lv == 2) radar.obj[i].alarm_lvl = 3;
        else                                                     radar.obj[i].alarm_lvl = 0xF;
        radar.obj[i].dist_m = get_Radar_RearObjectInfo(i)->Msg.obj_pos;
    }

    // 確認 8 個物件只要其中一個警報等級 Level 1, 就要顯示上下紅色危險漸層
    uint8_t alarm_cfm = 0;
    for (int i = 0; i < 8; i++) {
        if (radar.obj[i].alarm_lvl == 1) {
            alarm_cfm = 1;
            break;
        }
    }
    radar.alarm = alarm_cfm;

    Refresh_RadarData(radar);
}
// ========================= Radar Layer ==============================

// ====================== Protobuf Decode ========================================
void protobuf_decode(uint8_t* buffer, uint32_t size){

    pb_istream_t decode_stream = pb_istream_from_buffer(buffer, size);

    HmiMenu m_decode = HmiMenu_init_default;

    if (!pb_decode(&decode_stream, HmiMenu_fields, &m_decode)) {
        printf("Decoding failed: %s\n", PB_GET_ERROR(&decode_stream));
        return;
    }

    if (m_decode.method == Method_GET) {
        Response_ScreenLayout_ToSG_proto();
        return;
    }

    sys_proto_version = m_decode.proto_version;

    if (m_decode.method == Method_SET) {
        if (m_decode.has_display_config) {

            // ================= 確認至少一個Screen 的屬性 visible 與 enable皆為 true ==============================================
            uint8_t visible_cnt = 0;
            uint8_t screen_count = m_decode.has_display_config;
            if (screen_count > 0 && screen_count <= DATA_SCREENS_NUM_MAX) {
                for (int i = 0; i < screen_count; i++) {
                    uint8_t idx = m_decode.display_config.screens[i].index;
                    if (idx < DATA_SCREENS_NUM_MAX) { // idx 合理範圍 0 ~ 9
                        if (m_decode.display_config.screens[i].visible == true && m_decode.display_config.screens[i].enable == true) {
                            visible_cnt++;
                        }
                    }
                }
            }
            // ================= 確認至少一個Screen 的屬性 visible 與 enable皆為 true ==============================================

            if (visible_cnt > 0) {
                // ----------------------------對HMI設定 Screen Layout---------------------------------
                if (screen_count > 0 && screen_count <= DATA_SCREENS_NUM_MAX) {

                    for (int i = 0; i < screen_count; i++) {
                        uint8_t idx = m_decode.display_config.screens[i].index;

                        if (idx < DATA_SCREENS_NUM_MAX) { // idx 合理範圍 0 ~ 9
                            data_screens[idx].enable    = m_decode.display_config.screens[i].enable;
                            data_screens[idx].visible   = m_decode.display_config.screens[i].visible;

                            // 取得 Field數量
                            uint8_t field_num = m_decode.display_config.screens[i].fields_count;
                            if (field_num > FIELD_NUM_LIMIT) field_num = FIELD_NUM_LIMIT;
                            else if (field_num == 0) field_num = 1;
                            data_screens[idx].field_num = field_num;

                            for (int f_idx = 0; f_idx < field_num; f_idx++) {
                                uint8_t fd_type = m_decode.display_config.screens[i].fields[f_idx] - 1;
                                if (fd_type >= FD_TOTAL_NUM) fd_type = 0; // 避免輸入超出範圍之FD_Data設定
                                printf("idx = %d, f_idx = %d, fd_type = %d\n", idx, f_idx, fd_type);
                                if (fd_type == 23 && f_idx != 0){ // 非field[0] 被設定成 Navigation 強制改成 Speed
                                    fd_type = 0;
                                }
                                data_screens[idx].field_data[f_idx] = FieldData_Strings[fd_type];
                            }
                        }
                    }
                }
                Update_DataScreen();
                // ----------------------------對HMI設定 Screen Layout---------------------------------
            }
        }
    }

    if (m_decode.has_bike) {
        if (m_decode.bike.has_frame_number) {
            memcpy(sys_frame_number, m_decode.bike.frame_number,sizeof(sys_frame_number));
        }
    }

    if (m_decode.has_e_parts) {
        if (m_decode.e_parts.has_sg) {
            if (m_decode.e_parts.sg.has_model_name) {
                memcpy(sys_sg_model_name, m_decode.e_parts.sg.model_name, sizeof(sys_sg_model_name));
            }
            if (m_decode.e_parts.sg.has_firmware_version) {
                memcpy(sys_sg_fw_ver, m_decode.e_parts.sg.firmware_version, sizeof(sys_sg_fw_ver));
            }
            if (m_decode.e_parts.sg.has_hardware_version) {
                memcpy(sys_sg_hw_ver, m_decode.e_parts.sg.hardware_version, sizeof(sys_sg_hw_ver));
            }
            if (m_decode.e_parts.sg.has_serial_number) {
                memcpy(sys_sg_psn, m_decode.e_parts.sg.serial_number, sizeof(sys_sg_psn));
            }
            if (m_decode.e_parts.sg.has_mac_address) {
                memcpy(sys_sg_mac, m_decode.e_parts.sg.mac_address, sizeof(sys_sg_mac));
            }
        }

        if (m_decode.e_parts.has_drive_chain) {
            if (m_decode.e_parts.drive_chain.has_model_name) {
                memcpy(sys_syncdrive_model_name, m_decode.e_parts.drive_chain.model_name, sizeof(sys_syncdrive_model_name));
            }
            if (m_decode.e_parts.drive_chain.has_firmware_version) {
                memcpy(sys_syncdrive_fw_ver, m_decode.e_parts.drive_chain.firmware_version, sizeof(sys_syncdrive_fw_ver));
            }
            if (m_decode.e_parts.drive_chain.has_hardware_version) {
                memcpy(sys_syncdrive_hw_ver, m_decode.e_parts.drive_chain.hardware_version, sizeof(sys_syncdrive_hw_ver));
            }
            if (m_decode.e_parts.drive_chain.has_serial_number) {
                memcpy(sys_syncdrive_psn, m_decode.e_parts.drive_chain.serial_number, sizeof(sys_syncdrive_psn));
            }
        }

        sys_energypak_exist = (uint8_t)m_decode.e_parts.has_energy_pak;

        if (m_decode.e_parts.has_energy_pak) {
            if (m_decode.e_parts.energy_pak.has_model_name) {
                memcpy(sys_energypak_model_name, m_decode.e_parts.energy_pak.model_name, sizeof(sys_energypak_model_name));
            }
            if (m_decode.e_parts.energy_pak.has_firmware_version) {
                memcpy(sys_energypak_fw_ver, m_decode.e_parts.energy_pak.firmware_version, sizeof(sys_energypak_fw_ver));
            }
            if (m_decode.e_parts.energy_pak.has_hardware_version) {
                memcpy(sys_energypak_hw_ver, m_decode.e_parts.energy_pak.hardware_version, sizeof(sys_energypak_hw_ver));
            }
            if (m_decode.e_parts.energy_pak.has_serial_number) {
                memcpy(sys_energypak_psn, m_decode.e_parts.energy_pak.serial_number, sizeof(sys_energypak_psn));
            }
        }

        sys_subEnergypak_exist = (uint8_t)m_decode.e_parts.has_sub_energy_pak;

        if (m_decode.e_parts.has_sub_energy_pak) {
            if (m_decode.e_parts.sub_energy_pak.has_model_name) {
                memcpy(sys_subEnergypak_model_name, m_decode.e_parts.sub_energy_pak.model_name, sizeof(sys_subEnergypak_model_name));
            }
            if (m_decode.e_parts.sub_energy_pak.has_firmware_version) {
                memcpy(sys_subEnergypak_fw_ver, m_decode.e_parts.sub_energy_pak.firmware_version, sizeof(sys_subEnergypak_fw_ver));
            }
            if (m_decode.e_parts.sub_energy_pak.has_hardware_version) {
                memcpy(sys_subEnergypak_hw_ver, m_decode.e_parts.sub_energy_pak.hardware_version, sizeof(sys_subEnergypak_hw_ver));
            }
            if (m_decode.e_parts.sub_energy_pak.has_serial_number) {
                memcpy(sys_subEnergypak_psn, m_decode.e_parts.sub_energy_pak.serial_number, sizeof(sys_subEnergypak_psn));
            }
        }

        sys_rm1_exist = (uint8_t)m_decode.e_parts.has_remote1;

        if (m_decode.e_parts.has_remote1) {
            if (m_decode.e_parts.remote1.has_model_name) {
                memcpy(sys_rm1_model_name, m_decode.e_parts.remote1.model_name, sizeof(sys_rm1_model_name));
            }
            if (m_decode.e_parts.remote1.has_firmware_version) {
                memcpy(sys_rm1_fw_ver, m_decode.e_parts.remote1.firmware_version, sizeof(sys_rm1_fw_ver));
            }
            if (m_decode.e_parts.remote1.has_hardware_version) {
                memcpy(sys_rm1_hw_ver, m_decode.e_parts.remote1.hardware_version, sizeof(sys_rm1_hw_ver));
            }
            if (m_decode.e_parts.remote1.has_serial_number) {
                memcpy(sys_rm1_psn, m_decode.e_parts.remote1.serial_number, sizeof(sys_rm1_psn));
            }
        }

        sys_rm2_exist = (uint8_t)m_decode.e_parts.has_remote2;

        if (m_decode.e_parts.has_remote2) {
            if (m_decode.e_parts.remote2.has_model_name) {
                memcpy(sys_rm2_model_name, m_decode.e_parts.remote2.model_name, sizeof(sys_rm2_model_name));
            }
            if (m_decode.e_parts.remote2.has_firmware_version) {
                memcpy(sys_rm2_fw_ver, m_decode.e_parts.remote2.firmware_version, sizeof(sys_rm2_fw_ver));
            }
            if (m_decode.e_parts.remote2.has_hardware_version) {
                memcpy(sys_rm2_hw_ver, m_decode.e_parts.remote2.hardware_version, sizeof(sys_rm2_hw_ver));
            }
            if (m_decode.e_parts.remote2.has_serial_number) {
                memcpy(sys_rm2_psn, m_decode.e_parts.remote2.serial_number, sizeof(sys_rm2_psn));
            }
        }

        sys_rm_count = sys_rm1_exist + sys_rm2_exist;

        sys_dp_exist = (uint8_t)m_decode.e_parts.has_display;

        if (m_decode.e_parts.has_display) {
            if (m_decode.e_parts.display.has_model_name) {
                memcpy(sys_dp_model_name, m_decode.e_parts.display.model_name, sizeof(sys_dp_model_name));
            }
            if (m_decode.e_parts.display.has_firmware_version) {
                memcpy(sys_dp_fw_ver, m_decode.e_parts.display.firmware_version, sizeof(sys_dp_fw_ver));
            }
            if (m_decode.e_parts.display.has_hardware_version) {
                memcpy(sys_dp_hw_ver, m_decode.e_parts.display.hardware_version, sizeof(sys_dp_hw_ver));
            }
            if (m_decode.e_parts.display.has_serial_number) {
                memcpy(sys_dp_psn, m_decode.e_parts.display.serial_number, sizeof(sys_dp_psn));
            }
        }

        sys_radar_exist = (uint8_t)m_decode.e_parts.has_radar;

        if (m_decode.e_parts.has_radar) {
            if (m_decode.e_parts.radar.has_model_name) {
                memcpy(sys_radar_model_name, m_decode.e_parts.radar.model_name, sizeof(sys_radar_model_name));
            }
            if (m_decode.e_parts.radar.has_firmware_version) {
                memcpy(sys_radar_fw_ver, m_decode.e_parts.radar.firmware_version, sizeof(sys_radar_fw_ver));
            }
            if (m_decode.e_parts.radar.has_hardware_version) {
                memcpy(sys_radar_hw_ver, m_decode.e_parts.radar.hardware_version, sizeof(sys_radar_hw_ver));
            }
            if (m_decode.e_parts.radar.has_serial_number) {
                memcpy(sys_radar_psn, m_decode.e_parts.radar.serial_number, sizeof(sys_radar_psn));
            }
        }

        sys_tailLight_exist = (uint8_t)m_decode.e_parts.has_tail_light;

        if (m_decode.e_parts.has_tail_light) {
            if (m_decode.e_parts.tail_light.has_model_name) {
                memcpy(sys_tailLight_model_name, m_decode.e_parts.tail_light.model_name, sizeof(sys_tailLight_model_name));
            }
            if (m_decode.e_parts.tail_light.has_firmware_version) {
                memcpy(sys_tailLight_fw_ver, m_decode.e_parts.tail_light.firmware_version, sizeof(sys_tailLight_fw_ver));
            }
            if (m_decode.e_parts.tail_light.has_hardware_version) {
                memcpy(sys_tailLight_hw_ver, m_decode.e_parts.tail_light.hardware_version, sizeof(sys_tailLight_hw_ver));
            }
            if (m_decode.e_parts.tail_light.has_serial_number) {
                memcpy(sys_tailLight_psn, m_decode.e_parts.tail_light.serial_number, sizeof(sys_tailLight_psn));
            }
        }

        sys_eshifting_exist = (uint8_t)m_decode.e_parts.has_e_shifting;

        if (m_decode.e_parts.has_e_shifting) {
            if (m_decode.e_parts.e_shifting.has_model_name) {
                memcpy(sys_eshifting_model_name, m_decode.e_parts.e_shifting.model_name, sizeof(sys_eshifting_model_name));
            }
            if (m_decode.e_parts.e_shifting.has_firmware_version) {
                memcpy(sys_eshifting_fw_ver, m_decode.e_parts.e_shifting.firmware_version, sizeof(sys_eshifting_fw_ver));
            }
            if (m_decode.e_parts.e_shifting.has_hardware_version) {
                memcpy(sys_eshifting_hw_ver, m_decode.e_parts.e_shifting.hardware_version, sizeof(sys_eshifting_hw_ver));
            }
            if (m_decode.e_parts.e_shifting.has_serial_number) {
                memcpy(sys_eshifting_psn, m_decode.e_parts.e_shifting.serial_number, sizeof(sys_eshifting_psn));
            }
        }
    }

    if (m_decode.has_bike_config) {

        // TPMS 單位單獨顯示
        if (m_decode.bike_config.has_unit_config) {
            sys_tpms_unit = m_decode.bike_config.unit_config.tpms_unit; // 0 預設，走系統Default  1 公制 (kg, km, °C, bar, etc.)  2 英制 (lbs, mile, °F, psi, etc.)
        }

        if (m_decode.bike_config.has_ant_broadcast) {
            if (m_decode.bike_config.ant_broadcast.has_lev) {

                // ANT+ LEV 廣播開關
                ant_broadcast_exist = m_decode.bike_config.ant_broadcast.lev.has_ant_enable;

                if (m_decode.bike_config.ant_broadcast.lev.has_ant_enable) {
                    sys_ant_broadcast = m_decode.bike_config.ant_broadcast.lev.ant_enable;  // System 內 ANT+ 廣播
                }

                if (m_decode.bike_config.ant_broadcast.lev.has_ant_id) {
                    sys_ant_lev_id = m_decode.bike_config.ant_broadcast.lev.ant_id;       // 取得SG20 ANT+ LEV ID
                }
            }
        }

        // 背光亮度
        backlight_auto_exist = m_decode.bike_config.has_backlight_auto;

        if (m_decode.bike_config.has_backlight_auto) {
            sys_backlight_auto = m_decode.bike_config.backlight_auto; // 背光選單內是否有 Auto選項
        }
        if (m_decode.bike_config.has_day_mode_value) {
            dayMode_value = m_decode.bike_config.day_mode_value;      // 取得SG20 白天亮度
        }
        if (m_decode.bike_config.has_night_mode_value) {
            nightMode_value = m_decode.bike_config.night_mode_value;  // 取得SG20 夜晚亮度
        }

        // 背光亮度模式
        brightness_mode_exist = m_decode.bike_config.has_brightness_mode;

        if (m_decode.bike_config.has_brightness_mode) {
            brightness_mode = m_decode.bike_config.brightness_mode;  // 取得SG20 背光亮度模式 Auto = 1, Day = 2, Night = 3
        }

        sys_radar_config_exist = m_decode.bike_config.has_radar_config;

        // 雷達功能選項
        if (m_decode.bike_config.has_radar_config) {
            if (m_decode.bike_config.radar_config.has_alarm_func_enable) {
                sys_radar_alarm_func = m_decode.bike_config.radar_config.alarm_func_enable;     // 取得SG20 雷達UI顯示 開/關
            }
            if (m_decode.bike_config.radar_config.has_alarm_beep_enable) {
                sys_radar_alarm_sound = m_decode.bike_config.radar_config.alarm_beep_enable;     // 取得SG20 雷達聲音   開/關
            }
        }

        // 取得 SG20 E-Lock Setting  相關參數
        if (m_decode.bike_config.has_elock_config) {

            if (m_decode.bike_config.elock_config.has_poweron_lock_enable) { // 開機上鎖 {開/關}
                sys_power_lock = m_decode.bike_config.elock_config.poweron_lock_enable;
            }

            if (m_decode.bike_config.elock_config.has_stationary_mode) {    // 待機無操作自動上鎖 {30秒/60秒/120秒/關}

                switch (m_decode.bike_config.elock_config.stationary_mode) {
                    case StationaryLockMode_STATIONARY_30S:
                        sys_auto_lock = 0;
                        break;
                    case StationaryLockMode_STATIONARY_60S:
                        sys_auto_lock = 1;
                        break;
                    case StationaryLockMode_STATIONARY_120S:
                        sys_auto_lock = 2;
                        break;
                    default:
                        sys_auto_lock = 3;
                        break;
                }
            }

            if (m_decode.bike_config.elock_config.has_op_sound_enable) {     // E-Lock 提示音 {開/關}
                sys_op_sound_of_lock = m_decode.bike_config.elock_config.op_sound_enable;
            }

            if (m_decode.bike_config.elock_config.has_motion_alarm_enable) { // 移動警報 {開/關}
                sys_motion_alarm_of_lock = m_decode.bike_config.elock_config.motion_alarm_enable;
            }
        }
    }

    if (m_decode.has_accessories) {
        // 取得SG傳來的TPMS資訊
        if (m_decode.accessories.has_giant_tpms) {
            memcpy(&sys_giant_tpms, &m_decode.accessories.giant_tpms, sizeof(GiantTpmsInfo));

             // front
            if (m_decode.accessories.giant_tpms.has_front) {

                if (m_decode.accessories.giant_tpms.front.has_info) {
                    if (m_decode.accessories.giant_tpms.front.info.has_mac_id) {
                        memcpy(sys_giant_tpms_front_mac_id, m_decode.accessories.giant_tpms.front.info.mac_id, sizeof(sys_giant_tpms_front_mac_id));
                    }
                }
            }

             // rear
            if (m_decode.accessories.giant_tpms.has_rear) {

                if (m_decode.accessories.giant_tpms.rear.has_info) {
                    if (m_decode.accessories.giant_tpms.rear.info.has_mac_id) {
                        memcpy(sys_giant_tpms_rear_mac_id, m_decode.accessories.giant_tpms.rear.info.mac_id, sizeof(sys_giant_tpms_rear_mac_id));
                    }
                }
            }
        }

        for (int i = 0; i < 5; i++) {
            memcpy(&sys_remote_airs[i], &m_decode.accessories.remote_airs[i], sizeof(RemoteAirInfo));
        }

    }

    if (m_decode.has_commands) {
        if (m_decode.commands.has_elock) {
            if (m_decode.commands.elock.elock_cmd == ElockCommandType_ELCK_CMD_UNLOCK) {
                if (m_decode.commands.elock.has_box_index) { // 從SG取得 AES Key index(傳輸密碼時加密用)
                    sys_aes_key_index = m_decode.commands.elock.box_index;
                    printf("box_index:%d\n", sys_aes_key_index);
                }
            }
        }
    }

    if (m_decode.has_cal_func) {
        if (m_decode.cal_func.eshift_type == CalEshiftType_CAL_ES_TYPE_SHIMANO) {
            shimano_eshift_calibration_exist = 1;
        } else if (m_decode.cal_func.eshift_type == CalEshiftType_CAL_ES_TYPE_NULL) {
            shimano_eshift_calibration_exist = 0;
        }
    }

    if (m_decode.accessory_scan.has_result) {
        scan_list_mutex_lock();
        memcpy(&sys_acc_scan_result, &m_decode.accessory_scan.result, sizeof(AccessoryScanResult));
        scan_list_mutex_unlock();
    }


     printf("\n");
}
// ====================== Protobuf Decode ========================================

// ====================== Protobuf Receive ======================
static void protobuf_handler(uint8_t *buffer, uint32_t size){


    printf("====================== protobuf_handler ==========================\n");
    for (int i = 0; i < size; i++) {
        if (i % 16 == 0) {
            printf("\n");
        }
        printf("0x%02X,", buffer[i]);
    }
    printf("\n====================== protobuf_handler ==========================\n");

    protobuf_decode(buffer, size);

    release_Protobuf_Memory();
}
// ====================== Protobuf Receive ======================

// ========================== Protobuf Tx ======================================================
TxProtobufContainer tpc;

static uint8_t tx_protobuf_buf[512] = {0};

void encode_tx_protobuf_buf(const void *src_struct){

    pb_ostream_t stream = pb_ostream_from_buffer(tx_protobuf_buf, sizeof(tx_protobuf_buf));

    bool status = pb_encode(&stream, HmiMenu_fields, src_struct);
    if (!status) {
        printf("Encoding failed: %s\n", PB_GET_ERROR(&stream));
        return;
    }

    printf("Encoded successfully, size: %d bytes\n", stream.bytes_written);

    for (size_t i = 0; i < stream.bytes_written; i++) {
        printf("0x%02X, ", tx_protobuf_buf[i]);
        if ((i + 1) % 16 == 0)
            printf("\n");
    }
    printf("\n");

    if (tpc.status == TX_IDLE) {
        tpc.size   = stream.bytes_written;
        tpc.buffer = tx_protobuf_buf;
        tpc.status = TX_START;
    }
}

ProtocolVersion proto_version = ProtocolVersion_VERSION_1_0_3;

void Send_Language_Setting_ToSG_proto(){

    HmiMenu m_encode = HmiMenu_init_default;

    m_encode.source   = data_source;

    m_encode.method        = Method_SET;
    m_encode.proto_version = proto_version;

    // =============== bikeConfig -> Language ===========================
    m_encode.has_bike_config = true;
    m_encode.bike_config.has_language = true;
    m_encode.bike_config.language     = to_d_lang(sys_lang);
    // =============== bikeConfig -> Language ===========================

    encode_tx_protobuf_buf((const void *)&m_encode);
}

void Send_Unit_Setting_ToSG_proto(){

    HmiMenu m_encode = HmiMenu_init_default;

    m_encode.source   = data_source;

    m_encode.method        = Method_SET;
    m_encode.proto_version = proto_version;

    // =============== bikeConfig -> Unit ===========================
    m_encode.has_bike_config = true;
    m_encode.bike_config.has_sys_unit = true;
    m_encode.bike_config.sys_unit     = sys_unit;  // 0:公制 1:英制

    m_encode.bike_config.has_unit_config         = true;
    m_encode.bike_config.unit_config.global_unit = (UnitSystem)sys_unit + 1;   // 0 預設，走系統Default  1 公制 (kg, km, °C, bar, etc.)  2 英制 (lbs, mile, °F, psi, etc.)
    m_encode.bike_config.unit_config.tpms_unit   = (UnitSystem)sys_tpms_unit;  // 0 預設，走系統Default  1 公制 (kg, km, °C, bar, etc.)  2 英制 (lbs, mile, °F, psi, etc.)
    // =============== bikeConfig -> Unit ===========================

    encode_tx_protobuf_buf((const void *)&m_encode);
}

void Send_UTC_Time_Setting_ToSG_proto(){

    HmiMenu m_encode = HmiMenu_init_default;

    m_encode.source   = data_source;

    m_encode.method        = Method_SET;
    m_encode.proto_version = proto_version;

    // =============== bikeConfig -> Timestamp ===========================
    m_encode.has_bike_config = true;
    m_encode.bike_config.has_timestamp = true;

    // ------------------------------------------------------------------------------------
    printf("%d-%d-%d %d:%d\n", set_date_year, set_date_month, set_date_day, set_time_hour, set_time_minute);

    struct tm time_info = {0};

    time_info.tm_year = set_date_year - 1900;  // 年份從 1900 開始計算
    time_info.tm_mon  = set_date_month - 1;    // 月份從 0 開始（11 表示 12 月）
    time_info.tm_mday = set_date_day;
    time_info.tm_hour = set_time_hour;
    time_info.tm_min  = set_time_minute;
    time_info.tm_sec  = 0;

    int8_t utc_zone  = get_SG_SensorsTimeStampPage1()->Msg.utc; // 15分鐘為單位  GMT+8 = +32
    time_t timestamp = mktime(&time_info) - (time_t)utc_zone * 15 * 60;;

    printf("Send timestamp: %llu ^.^\n", timestamp);
    // ------------------------------------------------------------------------------------

    m_encode.bike_config.timestamp = timestamp;
    // =============== bikeConfig -> Timestamp ===========================

    encode_tx_protobuf_buf((const void *)&m_encode);
}

void Send_DayMode_Setting_ToSG_proto(){

    HmiMenu m_encode = HmiMenu_init_default;

    m_encode.source   = data_source;

    m_encode.method        = Method_SET;
    m_encode.proto_version = proto_version;

    // =============== bikeConfig -> dayMode_value =============
    m_encode.has_bike_config = true;
    m_encode.bike_config.has_day_mode_value = true;
    m_encode.bike_config.day_mode_value     = dayMode_value;
    // =============== bikeConfig -> dayMode_value =============

    encode_tx_protobuf_buf((const void *)&m_encode);
}

void Send_NightMode_Setting_ToSG_proto(){

    HmiMenu m_encode = HmiMenu_init_default;

    m_encode.source   = data_source;

    m_encode.method        = Method_SET;
    m_encode.proto_version = proto_version;

    // =============== bikeConfig -> nightMode_value =============
    m_encode.has_bike_config = true;
    m_encode.bike_config.has_night_mode_value = true;
    m_encode.bike_config.night_mode_value     = nightMode_value;
    // =============== bikeConfig -> nightMode_value =============

    encode_tx_protobuf_buf((const void *)&m_encode);
}

void Send_Brightness_Mode_Setting_ToSG_proto(){

    HmiMenu m_encode = HmiMenu_init_default;

    m_encode.source   = data_source;

    m_encode.method        = Method_SET;
    m_encode.proto_version = proto_version;

    // =============== bikeConfig -> brightness_mode ==================
    m_encode.has_bike_config = true;
    m_encode.bike_config.has_brightness_mode = true;
    m_encode.bike_config.brightness_mode     = brightness_mode;
    // =============== bikeConfig -> brightness_mode ==================

    encode_tx_protobuf_buf((const void *)&m_encode);
}

void Send_BacklightAuto_Setting_ToSG_proto(){

    HmiMenu m_encode = HmiMenu_init_default;

    m_encode.source   = data_source;

    m_encode.method        = Method_SET;
    m_encode.proto_version = proto_version;

    // =============== bikeConfig -> backlight_auto ==================
    m_encode.has_bike_config = true;
    m_encode.bike_config.has_backlight_auto = true;
    m_encode.bike_config.backlight_auto     = sys_backlight_auto;
    // =============== bikeConfig -> backlight_auto ==================

    encode_tx_protobuf_buf((const void *)&m_encode);
}

void Send_RadarConfig_Setting_ToSG_proto(){

    HmiMenu m_encode = HmiMenu_init_default;

    m_encode.source   = data_source;

    m_encode.method        = Method_SET;
    m_encode.proto_version = proto_version;

    // ================== bikeConfig -> radar_config ===========================
    m_encode.has_bike_config = true;
    m_encode.bike_config.has_radar_config = true;

    m_encode.bike_config.radar_config.has_alarm_func_enable = true;
    m_encode.bike_config.radar_config.alarm_func_enable     = sys_radar_alarm_func;

    m_encode.bike_config.radar_config.has_alarm_beep_enable = true;
    m_encode.bike_config.radar_config.alarm_beep_enable     = sys_radar_alarm_sound;
    // ================== bikeConfig -> radar_config ===========================

    encode_tx_protobuf_buf((const void *)&m_encode);
}

void Send_Restore_Default_Setting_ToSG_proto(){

    HmiMenu m_encode = HmiMenu_init_default;

    m_encode.source   = data_source;

    m_encode.method        = Method_SET;
    m_encode.proto_version = proto_version;

    m_encode.has_bike_config = true;

    // =============== bikeConfig -> Language ===========================
    m_encode.bike_config.has_language = true;
    m_encode.bike_config.language     = to_d_lang(sys_lang);
    // =============== bikeConfig -> Language ===========================

    // =============== bikeConfig -> Unit ==================================================
    m_encode.bike_config.has_sys_unit = true;
    m_encode.bike_config.sys_unit     = sys_unit;  // 0:公制 1:英制

    m_encode.bike_config.has_unit_config         = true;
    m_encode.bike_config.unit_config.global_unit = (UnitSystem)sys_unit + 1;  // 0 預設，走系統Default  1 公制 (kg, km, °C, bar, etc.)  2 英制 (lbs, mile, °F, psi, etc.)
    m_encode.bike_config.unit_config.tpms_unit   = (UnitSystem)0;             // TPMS單位 恢復預設 使用全域單位
    // =============== bikeConfig -> Unit ==================================================

    // =============== bikeConfig -> dayMode_value =============
    m_encode.bike_config.has_day_mode_value = true;
    m_encode.bike_config.day_mode_value     = dayMode_value;
    // =============== bikeConfig -> dayMode_value =============

    // =============== bikeConfig -> nightMode_value =============
    m_encode.bike_config.has_night_mode_value = true;
    m_encode.bike_config.night_mode_value     = nightMode_value;
    // =============== bikeConfig -> nightMode_value =============

    // =============== bikeConfig -> backlight_auto ==================
    m_encode.bike_config.has_backlight_auto = backlight_auto_exist;
    m_encode.bike_config.backlight_auto     = sys_backlight_auto;
    // =============== bikeConfig -> backlight_auto ==================

    // ========  bikeConfig -> first_use ==========
    m_encode.bike_config.has_first_use = true;
    m_encode.bike_config.first_use     = true;
    // ========  bikeConfig -> first_use ==========

    encode_tx_protobuf_buf((const void *)&m_encode);
}

void Send_Giant_Front_Tpms_Setting_ToSG_proto(){

    HmiMenu m_encode = HmiMenu_init_default;

    m_encode.source   = data_source;

    m_encode.method        = Method_SET;
    m_encode.proto_version = proto_version;

    // front
    m_encode.has_accessories                  = true;
    m_encode.accessories.has_giant_tpms       = true;
    m_encode.accessories.giant_tpms.has_front = true;

    m_encode.accessories.giant_tpms.front.has_psi_max = true;
    m_encode.accessories.giant_tpms.front.psi_max     = giant_front_psi_max;

    m_encode.accessories.giant_tpms.front.has_psi_min = true;
    m_encode.accessories.giant_tpms.front.psi_min     = giant_front_psi_min;

    encode_tx_protobuf_buf((const void *)&m_encode);
}

void Send_Giant_Rear_Tpms_Setting_ToSG_proto(){

    HmiMenu m_encode = HmiMenu_init_default;

    m_encode.source   = data_source;

    m_encode.method        = Method_SET;
    m_encode.proto_version = proto_version;

     // rear
    m_encode.has_accessories                 = true;
    m_encode.accessories.has_giant_tpms      = true;
    m_encode.accessories.giant_tpms.has_rear = true;

    m_encode.accessories.giant_tpms.rear.has_psi_max = true;
    m_encode.accessories.giant_tpms.rear.psi_max     = giant_rear_psi_max;

    m_encode.accessories.giant_tpms.rear.has_psi_min = true;
    m_encode.accessories.giant_tpms.rear.psi_min     = giant_rear_psi_min;

    encode_tx_protobuf_buf((const void *)&m_encode);
}

void Send_Elock_Password_ToSG_proto(uint8_t *pin_code, uint8_t len){

    HmiMenu m_encode = HmiMenu_init_default;

    m_encode.source   = data_source;

    m_encode.method        = Method_SET;
    m_encode.proto_version = proto_version;

    m_encode.has_commands        = true;
    m_encode.commands.has_elock  = true;

    m_encode.commands.elock.elock_cmd = ElockCommandType_ELCK_CMD_UNLOCK;

    //========= 讓SG知道用第幾把AES Key上鎖 ===================
    m_encode.commands.elock.has_box_index = true;
    m_encode.commands.elock.box_index     = sys_aes_key_index;

    // ----------- 產生 16byte AES 密文 --------------------
    // 取得當下 timestamp
    int8_t   utc_zone  = get_SG_SensorsTimeStampPage1()->Msg.utc;                                               // 15分鐘為單位  GMT+8 = +32
    uint32_t timestamp = (uint32_t)get_SG_SensorsTimeStampPage1()->Msg.t_stamp + (uint32_t)utc_zone * 15 * 60;  // 算出 加上UTC時區 後的 timestamp

    // =========== AES 編碼 ==============================
    uint8_t  aes_encode[16]   = {0};
    uint8_t  user_pin_code[8] = {0};
    uint8_t  aes_key_box      = sys_aes_key_index;

    memcpy(user_pin_code, pin_code, len);

    AES_Init(); // 初始化 AES

    aes_encrypt_with_pin(aes_key_box, user_pin_code, timestamp, aes_encode);

    // ======== 輸入加密後的 16 byte AES 密文 ==================
    m_encode.commands.elock.has_password_key  = true;
    m_encode.commands.elock.password_key.size = sizeof(aes_encode);
    memcpy(m_encode.commands.elock.password_key.bytes, aes_encode, sizeof(aes_encode));

    encode_tx_protobuf_buf((const void *)&m_encode);
}

void Send_Lock_CMD_ToSG_proto(){

    HmiMenu m_encode = HmiMenu_init_default;

    m_encode.source   = data_source;

    m_encode.method        = Method_SET;
    m_encode.proto_version = proto_version;

    m_encode.has_commands       = true;
    m_encode.commands.has_elock = true;
    m_encode.commands.elock.elock_cmd = ElockCommandType_ELCK_CMD_LOCK;

    encode_tx_protobuf_buf((const void *)&m_encode);
}

void Send_ELock_Related_Settings_ToSG_proto(){

    HmiMenu m_encode = HmiMenu_init_default;

    m_encode.source   = data_source;

    m_encode.method        = Method_SET;
    m_encode.proto_version = proto_version;

    m_encode.has_bike_config              = true;
    m_encode.bike_config.has_elock_config = true;

    m_encode.bike_config.elock_config.has_poweron_lock_enable = true;
    m_encode.bike_config.elock_config.poweron_lock_enable     = sys_power_lock;

    m_encode.bike_config.elock_config.has_stationary_mode = true;
    switch (sys_auto_lock) {  // {0: 30s}, {1: 60s}, {2: 120s}, {3: Off}
        case 0:
            m_encode.bike_config.elock_config.stationary_mode = StationaryLockMode_STATIONARY_30S;
            break;
        case 1:
            m_encode.bike_config.elock_config.stationary_mode = StationaryLockMode_STATIONARY_60S;
            break;
        case 2:
            m_encode.bike_config.elock_config.stationary_mode = StationaryLockMode_STATIONARY_120S;
            break;
        case 3:
            m_encode.bike_config.elock_config.stationary_mode = StationaryLockMode_STATIONARY_OFF;
            break;
        default:
            m_encode.bike_config.elock_config.stationary_mode = StationaryLockMode_STATIONARY_LOCK_MODE_NULL;
            break;
    }

    m_encode.bike_config.elock_config.has_op_sound_enable = true;
    m_encode.bike_config.elock_config.op_sound_enable     = sys_op_sound_of_lock;

    m_encode.bike_config.elock_config.has_motion_alarm_enable = true;
    m_encode.bike_config.elock_config.motion_alarm_enable     = sys_motion_alarm_of_lock;

    encode_tx_protobuf_buf((const void *)&m_encode);
}


void Response_ScreenLayout_ToSG_proto(){

    HmiMenu m_encode = HmiMenu_init_default;

    m_encode.source   = data_source;

    m_encode.method        = Method_RESPONSE;
    m_encode.proto_version = proto_version;

    m_encode.has_display_config = true;

    m_encode.display_config.screens_count = DATA_SCREENS_NUM_MAX;

    for (int idx = 0; idx < DATA_SCREENS_NUM_MAX; idx++) {
        m_encode.display_config.screens[idx].index       = idx;
        m_encode.display_config.screens[idx].enable      = data_screens[idx].enable;
        m_encode.display_config.screens[idx].visible     = data_screens[idx].visible;
        m_encode.display_config.screens[idx].fields_count = data_screens[idx].field_num;

        for (int f_idx = 0; f_idx < FIELD_NUM_LIMIT; f_idx++) {
            FieldDataType fd_type = (FieldDataType)(getFieldIndex((const char*)data_screens[idx].field_data[f_idx]) + 1);
            m_encode.display_config.screens[idx].fields[f_idx] = fd_type;
        }
    }

    encode_tx_protobuf_buf((const void *)&m_encode);
}

void Send_ANT_Broadcast_Setting_ToSG_proto(){

    HmiMenu m_encode = HmiMenu_init_default;

    m_encode.source   = data_source;

    m_encode.method        = Method_SET;
    m_encode.proto_version = proto_version;

    // =============== bikeConfig -> ant_broadcast ==========================
    m_encode.has_bike_config                              = true;
    m_encode.bike_config.has_ant_broadcast                = true;
    m_encode.bike_config.ant_broadcast.has_lev            = true;
    m_encode.bike_config.ant_broadcast.lev.has_ant_enable = true;
    m_encode.bike_config.ant_broadcast.lev.ant_enable     = sys_ant_broadcast;
    // =============== bikeConfig -> ant_broadcast ==========================

    encode_tx_protobuf_buf((const void *)&m_encode);
}

void Send_Forget_Front_TPMS_ToSG_proto(){

    // 命令SG刪除 "Front TPMS" 配對
    HmiMenu m_encode = HmiMenu_init_default;
    
    m_encode.source   = data_source;
    
    m_encode.method        = Method_SET;
    m_encode.proto_version = proto_version;

    m_encode.has_accessories                              = true;
    m_encode.accessories.has_giant_tpms                   = true;
    m_encode.accessories.giant_tpms.has_front             = true;
    m_encode.accessories.giant_tpms.front.has_info        = true;
    m_encode.accessories.giant_tpms.front.info.has_forget = true;
    m_encode.accessories.giant_tpms.front.info.forget     = true;
    
    encode_tx_protobuf_buf((const void *)&m_encode);
}

void Send_Forget_Rear_TPMS_ToSG_proto(){

    // 命令SG刪除 "Rear TPMS" 配對
    HmiMenu m_encode = HmiMenu_init_default;
    
    m_encode.source   = data_source;
    
    m_encode.method        = Method_SET;
    m_encode.proto_version = proto_version;

    m_encode.has_accessories                             = true;
    m_encode.accessories.has_giant_tpms                  = true;
    m_encode.accessories.giant_tpms.has_rear             = true;
    m_encode.accessories.giant_tpms.rear.has_info        = true;
    m_encode.accessories.giant_tpms.rear.info.has_forget = true;
    m_encode.accessories.giant_tpms.rear.info.forget     = true;

    encode_tx_protobuf_buf((const void *)&m_encode);
}

void Send_Scan_RemoteAir_Request_ToSG_proto(){

    HmiMenu m_encode = HmiMenu_init_default;
    
    m_encode.source   = data_source;

    m_encode.method        = Method_SET;
    m_encode.proto_version = proto_version;

    m_encode.has_accessory_scan                       = true;
    m_encode.accessory_scan.has_request               = true;
    m_encode.accessory_scan.request.scan_active_time  = AccessoryScanTime_ACCESSORY_SCAN_10S;
    m_encode.accessory_scan.request.device_type       = AccessoryDeviceType_ACCESSORY_REMOTE_AIR;
    m_encode.accessory_scan.request.protocol          = ProtocolType_BLE;

    encode_tx_protobuf_buf((const void *)&m_encode);
}

void Send_Stop_Scan_RemoteAir_Request_ToSG_proto(){

    HmiMenu m_encode = HmiMenu_init_default;
    
    m_encode.source   = data_source;

    m_encode.method        = Method_SET;
    m_encode.proto_version = proto_version;

    m_encode.has_accessory_scan                       = true;
    m_encode.accessory_scan.has_request               = true;
    m_encode.accessory_scan.request.scan_active_time  = AccessoryScanTime_ACCESSORY_SCAN_STOP;
    m_encode.accessory_scan.request.device_type       = AccessoryDeviceType_ACCESSORY_REMOTE_AIR;
    m_encode.accessory_scan.request.protocol          = ProtocolType_BLE;

    encode_tx_protobuf_buf((const void *)&m_encode);
}

void Send_Scan_TPMS_Request_ToSG_proto() {

    HmiMenu m_encode = HmiMenu_init_default;
    
    m_encode.source   = data_source;

    m_encode.method        = Method_SET;
    m_encode.proto_version = proto_version;

    m_encode.has_accessory_scan                       = true;
    m_encode.accessory_scan.has_request               = true;
    m_encode.accessory_scan.request.scan_active_time  = AccessoryScanTime_ACCESSORY_SCAN_10S;
    m_encode.accessory_scan.request.device_type       = AccessoryDeviceType_ACCESSORY_GIANT_TPMS;
    m_encode.accessory_scan.request.protocol          = ProtocolType_BLE;

    encode_tx_protobuf_buf((const void *)&m_encode);
}

void Send_Bond_Accessory_Request_ToSG_proto(AccessoryModule bond_accessory) {

    HmiMenu m_encode = HmiMenu_init_default;
    
    m_encode.source   = data_source;

    m_encode.method        = Method_SET;
    m_encode.proto_version = proto_version;

    m_encode.has_accessories = true;
    
    memcpy(&m_encode.accessories, &bond_accessory, sizeof(AccessoryModule));

    encode_tx_protobuf_buf((const void *)&m_encode);
}

void Send_Bond_Remote_Air_Request_ToSG_proto(AccessoryModule bond_accessory) {

    HmiMenu m_encode = HmiMenu_init_default;
    
    m_encode.source   = data_source;

    m_encode.method        = Method_SET;
    m_encode.proto_version = proto_version;

    m_encode.has_accessory_scan                       = true;
    m_encode.accessory_scan.has_request               = true;
    m_encode.accessory_scan.request.scan_active_time  = AccessoryScanTime_ACCESSORY_SCAN_STOP;
    m_encode.accessory_scan.request.device_type       = AccessoryDeviceType_ACCESSORY_REMOTE_AIR;
    m_encode.accessory_scan.request.protocol          = ProtocolType_BLE;

    m_encode.has_accessories = true;
    
    memcpy(&m_encode.accessories, &bond_accessory, sizeof(AccessoryModule));

    encode_tx_protobuf_buf((const void *)&m_encode);
}

void Send_Forget_Left_Remote_Air_ToSG_proto(){

    HmiMenu m_encode = HmiMenu_init_default;
    
    m_encode.source   = data_source;
    
    m_encode.method        = Method_SET;
    m_encode.proto_version = proto_version;

    for (int i = 0; i < 5; i++) {
        if (sys_remote_airs[i].type == RemoteAirType_REMOTE_AIR_TYPE_LEFT) {
            m_encode.has_accessories                            = true;
            m_encode.accessories.remote_airs_count              = 1;
            m_encode.accessories.remote_airs[0].type            = RemoteAirType_REMOTE_AIR_TYPE_LEFT;
            m_encode.accessories.remote_airs[0].has_info        = true;
            m_encode.accessories.remote_airs[0].info            = sys_remote_airs[i].info;
            m_encode.accessories.remote_airs[0].info.has_forget = true;
            m_encode.accessories.remote_airs[0].info.forget     = true;
            break;
        }
    }

    encode_tx_protobuf_buf((const void *)&m_encode);
}

void Send_Forget_Right_Remote_Air_ToSG_proto(){

    HmiMenu m_encode = HmiMenu_init_default;
    
    m_encode.source   = data_source;
    
    m_encode.method        = Method_SET;
    m_encode.proto_version = proto_version;

    for (int i = 0; i < 5; i++) {
        if (sys_remote_airs[i].type == RemoteAirType_REMOTE_AIR_TYPE_RIGHT) {
            m_encode.has_accessories                        = true;
            m_encode.accessories.remote_airs_count              = 1;
            m_encode.accessories.remote_airs[0].type            = RemoteAirType_REMOTE_AIR_TYPE_RIGHT;
            m_encode.accessories.remote_airs[0].has_info        = true;
            m_encode.accessories.remote_airs[0].info            = sys_remote_airs[i].info;
            m_encode.accessories.remote_airs[0].info.has_forget = true;
            m_encode.accessories.remote_airs[0].info.forget     = true;
            break;
        }
    }

    encode_tx_protobuf_buf((const void *)&m_encode);
}

// =============================== GET UTC Time from SG ======================================================
#include <time.h>

void get_utc_time_from_SG(){

        int8_t utc_zone  = get_SG_SensorsTimeStampPage1()->Msg.utc; // 15分鐘為單位  GMT+8 = +32

        // 算出 加上UTC時區 後的 timestamp
        time_t timestamp = (time_t)get_SG_SensorsTimeStampPage1()->Msg.t_stamp + (time_t)utc_zone * 15 * 60;

        if (timestamp < 946684800UL) {
            // 如果 SG20 傳來的時間早於 2000/01/01 00:00:00，則強制設定為該時間。
            timestamp = 946684800UL;
        } else if (timestamp >= 4102444740UL) {
            // 如果 SG20 傳來的時間超出 2099/12/31 23:59:00，則強制設定為該時間。
            timestamp = 4102444740UL;
        }

        struct tm *utc_time = gmtime(&timestamp);

        date_year  = utc_time->tm_year + 1900;
        date_month = utc_time->tm_mon + 1;
        date_day   = utc_time->tm_mday;

        time_hour   = utc_time->tm_hour;
        time_minute = utc_time->tm_min;

        // xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
        //// 打印結果
        //char buffer[80];
        //strftime(buffer, sizeof(buffer), "get_utc_time_from_SG: %Y-%m-%d %H:%M:%S", utc_time);
        //printf("%s\n", buffer);
        // xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
}
// =============================== GET UTC Time from SG ======================================================

void Set_UI_Status(){

    switch (GET_UI()){
    case STATE1_WELCOM:
    case STATE2_BATT_BAR:
    case STATE18_STARTUP_TPMS:
        SetUIStatus(UI_STATUS_WELCOM);
        break;
    case STATE3_FIRST_USE:
        SetUIStatus(UI_STATUS_FIRST_USE);
        break;
    case STATE4_RIDING:
        SetUIStatus(UI_STATUS_RIDING);
        break;
    case STATE5_WALK_AST:
        SetUIStatus(UI_STATUS_WALK_AST);
        break;
    case STATE6_AST_MENU:
        SetUIStatus(UI_STATUS_AST_SWITCH);
        break;
    case STATE7_POP_UP:
        SetUIStatus(UI_STATUS_POP_UP);
        break;
    case STATE8_MENU:
        SetUIStatus(UI_STATUS_MENU);
        break;
    case STATE9_SHUTDOWN:
        SetUIStatus(UI_STATUS_SHUTDOWN);
        break;
    case STATE11_CHARGE:
        SetUIStatus(UI_STATUS_CHARGING);
        break;
    case STATE12_NOSCREEN:
        SetUIStatus(UI_STATUS_NOSCREEN);
        break;
    case STATE13_ESHIFT:
        SetUIStatus(UI_STATUS_ESHIFT);
        break;
    case STATE14_ELOCK:
        SetUIStatus(UI_STATUS_ELOCK);
        break;
    case STATE15_COUNTDOWN:
        SetUIStatus(UI_STATUS_COUNTDOWN);
        break;
    case STATE16_PIN_ENTRY:
        SetUIStatus(UI_STATUS_PIN_ENTRY);
        break;
    case STATE17_ESHIFT_CAL:
        SetUIStatus(UI_STATUS_ESHIFT_CAL); // ui_status = 0x10 
        break;
    default:
        SetUIStatus(UI_STATUS_NULL);
        break;
    }
}

#ifdef _WIN32
uint16_t distt      = 0;
uint16_t distt_100m = 65535;
uint16_t timm       = 3599;

uint8_t first_inss = 1;
uint8_t next_inss  = 2;
uint8_t nav_enn    = 1;

void navigation_function_test_button_process_debug(){

    if (L1_Single_Click == 1) {

        if (++first_inss > 37) first_inss = 1;
        if (++next_inss > 37)  next_inss = 1;
    }

    if (L3_Single_Click == 1) {
        if (--first_inss < 1) first_inss = 37;
        if (--next_inss < 1)  next_inss = 37;
    }

    if (L1_L3_Combo_Click == 1) { // win32 ctrl
        sys_lang++;
        sys_lang = sys_lang % NUM_LANGUAGES;
    }
}

void fake_ebike_data_for_win32_debug(){

    // 設定為Ride mode
    m_ebike->systemStatus.ridingMode = RIDING_MODE_ACTIVE;

    // 助力調整
    m_ebike->assistanceStatus.assistLevelLCD = 6;

    // 騎乘資料區
    m_ebike->ridingData.instantaneous.bikeSpeed = 236;
    m_ebike->ridingData.instantaneous.cadence   = 630;

    // 時間區
    m_ebike->timeInfo.enable                    = 1;
    m_ebike->timeInfo.displayTimeFormat         = 1; // 24小時
    get_SG_SensorsTimeStampPage1()->Msg.t_stamp = 1753699152;

    // 電池電量區
    m_ebike->systemStatus.systemStateOfCharge           = 100;
    get_SG_RemoteDisplayDataPage5()->Msg.algo_main_rsoc = 83;
    get_SG_RemoteDisplayDataPage5()->Msg.mbs            = 2;

    // Screen Layout區
    //data_screens[0].field_num = 2;
    //data_screens[0].field_data[0] = FieldData_Strings[FD_NAVIGATION];
    //data_screens[0].field_data[1] = FieldData_Strings[FD_REAR_TPMS];

    // 胎壓偵測區 (前輪)
    get_SG_SensorsTimeStampPage2()->Msg.ft_conn = 2; // 0未配, 1已配未連, 2已連線
    get_SG_SensorsTimeStampPage2()->Msg.ft_psi  = 500;
    get_SG_SensorsTimeStampPage2()->Msg.ft_max  = 1300;
    get_SG_SensorsTimeStampPage2()->Msg.ft_min  = 150;
    get_SG_SensorsTimeStampPage2()->Msg.ft_tbl  = 3;

    sys_giant_tpms.front.info.has_mac_id = true;
    strcpy(sys_giant_tpms_front_mac_id, "E9A54612B4EE");

    sys_giant_tpms.front.has_psi_max = true;
    sys_giant_tpms.front.psi_max = get_SG_SensorsTimeStampPage2()->Msg.ft_max;

    sys_giant_tpms.front.has_psi_min = true;
    sys_giant_tpms.front.psi_min = get_SG_SensorsTimeStampPage2()->Msg.ft_min;

    sys_giant_tpms.front.info.has_protocol = true;
    sys_giant_tpms.front.info.protocol     = ProtocolType_BLE;


    // 胎壓偵測區 (後輪)
    get_SG_SensorsTimeStampPage3()->Msg.rt_conn = 1;  // 0未配, 1已配未連, 2已連線
    get_SG_SensorsTimeStampPage3()->Msg.rt_psi  = 400;
    get_SG_SensorsTimeStampPage3()->Msg.rt_max  = 1300;
    get_SG_SensorsTimeStampPage3()->Msg.rt_min  = 150;
    get_SG_SensorsTimeStampPage3()->Msg.rt_tbl  = 3;

    sys_giant_tpms.rear.info.has_mac_id = true;
    strcpy(sys_giant_tpms_rear_mac_id, "A8B64CF2B4FE");

    sys_giant_tpms.rear.has_psi_max = true;
    sys_giant_tpms.rear.psi_max = get_SG_SensorsTimeStampPage3()->Msg.rt_max;

    sys_giant_tpms.rear.has_psi_min = true;
    sys_giant_tpms.rear.psi_min = get_SG_SensorsTimeStampPage3()->Msg.rt_min;

    sys_giant_tpms.rear.info.has_protocol = true;
    sys_giant_tpms.rear.info.protocol     = ProtocolType_BLE;

    // 雷達區
    //get_SG_RadarTailLightInfo()->Msg.radar_en = 1;

    //get_Radar_RearObjectInfo(0)->Msg.obj_pos  = 100;
    //get_Radar_RearObjectInfo(0)->Msg.alarm_lv = 1;

    //get_Radar_RearObjectInfo(1)->Msg.obj_pos  = 150;
    //get_Radar_RearObjectInfo(1)->Msg.alarm_lv = 2;
    sys_radar_config_exist = 1;  // Menu Setting->Riding 出現Radar選項

    //E-Lock區
    get_SG_ElockInfo()->Msg.elok_en = 1;  // Menu Setting 出現E-Lock選項

    // 單位切換
    sys_unit = 0;

    // First use 測試區
    //m_ebike->systemStatus.displayMode = DISPLAY_MODE_FIRST_USE;

    get_SG_RemoteDisplayDataPage1()->Msg.d_lang = to_d_lang(LANG_EN);

    // Shimano E-Tube Isolation 測試 
    // m_ebike->systemStatus.displayMode = DISPLAY_MODE_ESHIFT_ETUBE_ISOLATION;

    m_ebike->statusNotification.lightStatus = 1;
}

uint8_t eshft_activity       = 0;
uint8_t eshft_desiredCadence = 60;
uint8_t eshft_gearIndex      = 8;
uint8_t eshft_rear_gearIndex = 3;
uint8_t eshft_operationMode  = 2;

void update_fake_ebike_navigation_data_for_win32_debug(){

    m_ebike->navigationInfo.distanceToFirstAction      = distt;
    m_ebike->navigationInfo.estimatedDistanceToArrival = distt_100m;
    m_ebike->navigationInfo.estimatedTimeOfArrival     = timm;
    m_ebike->navigationInfo.firstInstruction           = first_inss;
    m_ebike->navigationInfo.nextInstruction            = next_inss;
    m_ebike->navigationInfo.activity                   = nav_enn;
}

void update_fake_ebike_eshft_data_for_win32_debug(){

    m_ebike->eShiftingSystem.activity       = eshft_activity;
    m_ebike->eShiftingSystem.desiredCadence = eshft_desiredCadence;
    m_ebike->eShiftingSystem.gearIndex      = eshft_gearIndex;
    m_ebike->eShiftingSystem.rear_gearIndex = eshft_rear_gearIndex;
    m_ebike->eShiftingSystem.operationMode  = eshft_operationMode;
}
#endif

bool Layer1_OnTimer(ITUWidget* widget, char* param)
{

    // xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

    if (start_up == 0) {

        // 開機確認外部圖檔版本
        check_external_image_version();

        // 開機初始化 Pop Up FIFO
        initPopUpEvtFIFO();

        // Update m_ebike and get E-Bike Information
        m_ebike = get_eBikeDataCollection();

        // 開機讀取 Brand 參數
        Load_Brand();

        // 開機讀取 Lang 參數
        Load_Language();

        // 開機讀取 Unit 參數
        Load_Unit();

        // 開機讀取 Data Screen 參數
        Load_DataScreen();

        // 開機讀取 Focus Page
        Load_FocusPage();

        // 開機讀取 Radar Config
        Load_RadarConfig();

        // 開機讀取 PSN
        Load_PSN();

#if defined(_HMI20_GOMINI_)
        // 開機讀取 Light Sensor k_factor
        Load_ALS_K_Factor();
#endif

        // 註冊離開 MENU 的 handler 
        register_Slf_Event_handler(slf_event_handler);

        // 註冊 gsys remote display lib 收到的 Error code handler
        register_ErrorCode_Handler(error_code_handler);

        // 註冊 canbus_driver 收到的 PSN 寫入 handler
        register_PSN_storage_handler(psn_storage_hanlder);

        // 註冊 canbus_driver 收到的產測 PTC handler
        register_PTC_handler(ptc_handler);

        // 註冊 canbus_driver 收到的產測 圖檔更新 事件
        register_Image_Update_handler(image_update_handler);

        // 註冊 canbus_driver 收到的產測 字型更新 事件
        register_Font_Update_handler(font_update_handler);

        // 註冊 canbus_driver 收到 protobuf 事件
        register_Protobuf_Receive_handler(protobuf_handler);

        SET_UI(STATE1_WELCOM);

        start_up = 1;
    }

    // ======= 狀態改變時執行 only process 1 time ========
    if (is_ui_change()) {

        switch (ui) {
        case STATE1_WELCOM:
            Wlcm_show(brand_type);
            set_AstBG_ui_level(6); // 開機動畫固定顯示 Auto 顏色
#ifdef _WIN32
            fake_ebike_data_for_win32_debug();
#endif
            break;
        case STATE2_BATT_BAR:
            Vbb_show(m_ebike->systemStatus.systemStateOfCharge, 6);
            set_AstBG_ui_level(6); // 開機動畫固定顯示 Auto 顏色
            //Ask_SmartGataway_PSN(); 
            break;
        case STATE18_STARTUP_TPMS:
            StartupTPMS_show();
            break;
        case STATE3_FIRST_USE:
            focus_page = 0;
            Slf_ui_show_first_use();
            break;
        case STATE4_RIDING:
            Slf_ui_hide();       // 隱藏 Menu 頁面
            Tbar_ui_show(0);     // 顯示 Top Bar
            RidingData_show();   // 顯示 Riding Data
            Hbb_hide();          // 隱藏 Charging頁面
            Eshft_ui_hide();     // 隱藏 Eshift
            Elok_hide();         // 隱藏 E-Lock
            WalkAst_ui_hide();   // 隱藏 Walk Assist 頁面
            break;
        case STATE5_WALK_AST:
        case STATE6_AST_MENU:
            Tbar_ui_hide();     // 隱藏 Top Bar
            RidingData_hide();  // 隱藏 Riding Data
            Eshft_ui_hide();    // 隱藏 Eshift
            Elok_hide();        // 隱藏 E-Lock
            break;
        case STATE8_MENU:
            Slf_ui_show();
            uint8_t hide_delay = get_slf_show_delay_cnt();
            Tbar_ui_hide_with_delay(hide_delay);     // 隱藏 Top Bar
            RidingData_hide_with_delay(hide_delay);  // 隱藏 Riding Data
            Elok_hide();                             // 隱藏 E-Lock
            //Ask_FrameNumber_From_SG(); // 問 Smart Gateway Frame Number
            //Ask_SmartGateway_FW_HW();  // 問 Smart Gateway Firmware Version & Hardware Version
            //Ask_SmartGataway_PSN();    // 問 Smart Gateway PSN
            //Ask_SyncDrive_FW_PSN();    // 問 SyncDrive Firmware Version & Hardware Version & PSN
            //Ask_EnergyPak_FW_PSN();    // 問 EnergyPak Firmware Version & Hardware Version & PSN
            //Ask_SubEnergyPak_FW_PSN(); // 問 Sub EnergyPak Firmware Version & Hardware Version & PSN
            //Ask_RideDash_FW_HW();      // 問 RideDash Firmware Version & Hardware Version & PSN
            break;
        case STATE9_SHUTDOWN:
            Vbb_show_static(m_ebike->systemStatus.systemStateOfCharge, 0, 98); // 關機靜態顯示 剩餘電量%   98 * 17 = 1666 ms 
            set_Vbb_loading_time(2); // 2 * 17 = 34 ms 圖資Loading時間
            break;
        case STATE10_PTC:
            Wlcm_hide();        // 隱藏 Welcome Screen
            Vbb_hide();         // 隱藏 Verticak Battery Bar
            Pup_hide();         // 隱藏 Pop up
            RidingData_hide();  // 隱藏 Riding Data
            Tbar_ui_hide();     // 隱藏 Top Bar
            AstMenu_ui_hide();  // 隱藏 Assist Menu
            WalkAst_ui_hide();  // 隱藏 Walk Assist 頁面
            Slf_ui_hide();      // 隱藏 Menu 頁面
            Eshft_ui_hide();    // 隱藏 Eshift
            Elok_hide();        // 隱藏 E-Lock

            PTC_ui_Initial();   // 顯示 PTC 測試畫面
            break;
        case STATE11_CHARGE:
            Hbb_charging_detected(); // 偵測到充電器 顯示2秒

            Tbar_ui_hide_with_delay(20);     // 隱藏 Top Bar
            RidingData_hide_with_delay(20);  // 隱藏 Riding Data
            AstMenu_ui_hide();  // 隱藏 Assist Menu

            Wlcm_hide();        // 隱藏 Welcome Screen
            Vbb_hide();         // 隱藏 Verticak Battery Bar
            WalkAst_ui_hide();  // 隱藏 Walk Assist 頁面
            Slf_ui_hide_with_delay(20);  // 隱藏 Menu 頁面
            AstMenu_skip_start_up(); // 跳過 開機初次 助力等級切換 不進入 AST_MENU
            Eshft_ui_hide();    // 隱藏 Eshift
            Elok_hide_with_delay(20); // 隱藏 E-Lock
            break;
        case STATE13_ESHIFT:
            RidingData_hide();   // 隱藏 Riding Data
            Tbar_ui_show(0);     // 顯示 Top Bar
            Hbb_hide();          // 隱藏 Charging頁面

            break;
        case STATE14_ELOCK:
            Elok_show();
            uint8_t hide_delay_cnt = get_elok_show_delay_cnt();
            Tbar_ui_hide_with_delay(hide_delay_cnt);     // 隱藏 Top Bar
            RidingData_hide_with_delay(hide_delay_cnt);  // 隱藏 Riding Data

            if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_PIN_ENTRY) {
                Slf_ui_hide();                            // 隱藏 Menu 頁面
                Hbb_hide();                               // 隱藏 Charging頁面
            } else {
                Slf_ui_hide_with_delay(hide_delay_cnt);   // 隱藏 Menu 頁面
                Hbb_ui_hide_with_delay(hide_delay_cnt);   // 隱藏 Charging頁面
            }
            
            break;
        case STATE15_COUNTDOWN:
            Slf_ui_show_auto_lock_hint();
            hide_delay = get_slf_show_delay_cnt();
            Tbar_ui_hide_with_delay(hide_delay);     // 隱藏 Top Bar
            RidingData_hide_with_delay(hide_delay);  // 隱藏 Riding Data
            break;
        case STATE16_PIN_ENTRY:
            Slf_ui_show_enter_code();
            Elok_hide();
            RidingData_hide();  // 隱藏 Riding Data
            Tbar_ui_hide();     // 隱藏 Top Bar
            Hbb_hide();         // 隱藏 Charging頁面
            break;
        case STATE17_ESHIFT_CAL:
            break;
        }
    }
    // ======= 狀態改變時執行 only process 1 time ========

    UI_TopBar_Process(); // 避免Icon顯示延遲

    // ================ 持續執行 ======================
    switch (ui) {
    case STATE1_WELCOM:
    {
        uint8_t play_finish = Wlcm_play();
        if (play_finish) {
            SET_UI(STATE2_BATT_BAR);
        }
        break;
    }
    case STATE2_BATT_BAR:
    {
        uint8_t play_finish = Vbb_play();

        uint8_t sys_tpms_exist = 0;

        // 確認 TPMS 存在
        if (get_SG_SensorsTimeStampPage2()->Msg.ft_conn != 0 || get_SG_SensorsTimeStampPage3()->Msg.rt_conn != 0) {
            sys_tpms_exist = 1;
        }

        if (sys_tpms_exist == 1) { // 顯示 Startup TPMS Info
            if (play_finish) {
                SET_UI(STATE18_STARTUP_TPMS);
            }
        }
        else if (sys_tpms_exist == 0) { // 不需要顯示 Startup TPMS Info

            sys_first_use_check();

            if (get_vbb_nearly_finished() == 1) {
                if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_LOCKED || m_ebike->systemStatus.displayMode == DISPLAY_MODE_INCORRECT_PIN) {
                    Elok_show(); // 預先載入 上鎖ICON
                }

                if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_CHARGE) { // 預先載入 充電ICON
                    Hbb_charging(battLevel_main, battLevel_sub, mbs_chk, sbs_chk, 6); // 充電 固定顯示 AUTO顏色 字體 & 跑馬dot動畫
                }
            }

            if (play_finish) {
                if      (sys_first_use == 1) SET_UI(STATE4_RIDING);
                else if (sys_first_use == 0) SET_UI(STATE3_FIRST_USE);
                
                // 開機動畫跑完直接上鎖
                if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_LOCKED || m_ebike->systemStatus.displayMode == DISPLAY_MODE_PIN_ENTRY || m_ebike->systemStatus.displayMode == DISPLAY_MODE_INCORRECT_PIN) {
                    SET_UI(STATE14_ELOCK);
                }
            }
        }
        break;
    }
    case STATE18_STARTUP_TPMS:
    {
        uint8_t play_finish = UI_StartupTPMS_play();

        sys_first_use_check();

        if (get_stpms_nearly_finished() == 1) {
            if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_LOCKED || m_ebike->systemStatus.displayMode == DISPLAY_MODE_INCORRECT_PIN) {
                Elok_show(); // 預先載入 上鎖ICON
            }

            if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_CHARGE) { // 預先載入 充電ICON
                Hbb_charging(battLevel_main, battLevel_sub, mbs_chk, sbs_chk, 6); // 充電 固定顯示 AUTO顏色 字體 & 跑馬dot動畫
            }
        }

        if (play_finish) {
            if      (sys_first_use == 1) SET_UI(STATE4_RIDING);
            else if (sys_first_use == 0) SET_UI(STATE3_FIRST_USE);
            
            // 開機動畫跑完直接上鎖
            if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_LOCKED || m_ebike->systemStatus.displayMode == DISPLAY_MODE_PIN_ENTRY || m_ebike->systemStatus.displayMode == DISPLAY_MODE_INCORRECT_PIN) {
                SET_UI(STATE14_ELOCK);
            }

        }
        break;
    }
    case STATE4_RIDING:
    {
#ifdef _WIN32
        update_fake_ebike_navigation_data_for_win32_debug();
        update_fake_ebike_eshft_data_for_win32_debug();
#endif
        UI_RidingData_Process();

        if (Is_AstMenu_ui_show()) {
            SET_UI(STATE6_AST_MENU);
        }

        if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_WALK_ASSISTANCE) {
            SET_UI(STATE5_WALK_AST);
        }

        if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_MENU) {
            if (get_SG_RemoteDisplayDataPage0()->Msg.cfg_typ == cfg_typ) {
                SET_UI(STATE8_MENU);
            }
        }

        if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_LOCK_COUNTDOWN) {
            SET_UI(STATE15_COUNTDOWN);
        }

        if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_LOCKED || m_ebike->systemStatus.displayMode == DISPLAY_MODE_PIN_ENTRY || m_ebike->systemStatus.displayMode == DISPLAY_MODE_INCORRECT_PIN) {
            SET_UI(STATE14_ELOCK);
        }

        if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_NULL) {

            if (Is_Pup_Container_ui_show()) {
                SET_UI(STATE7_POP_UP);
            }
        }

        break;
    }
    case STATE5_WALK_AST:
    {
        WalkAst_ui_process();

        WalkAst_ui_show(m_ebike->assistanceStatus.assistLevelLCD, 0, sys_lang);  // 持續顯示 Walk Assist 頁面
        WalkAst_ui_working(get_SG_RemoteControlCmd()->Msg.w_ast, sys_lang);      // 顯示助推是否運行中

        if (m_ebike->systemStatus.displayMode != DISPLAY_MODE_WALK_ASSISTANCE) {
            WalkAst_ui_hide();   // 隱藏 Walk Assist 頁面
            SET_UI(STATE4_RIDING);
        }

        if (Is_Pup_Container_ui_show()) { // 助推中發生Error
            SET_UI(STATE7_POP_UP);
        }

        break;
    }
    case STATE6_AST_MENU:
    {
        set_AstMenu_remain_range(m_ebike->systemStatus.unitSystem, m_ebike->assistanceStatus.remainingRange); // 設置Assist Menu 剩餘里程

        if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_WALK_ASSISTANCE) { // ASSIST MENU 馬上切過去助推 WALK_ASSIST
            AstMenu_ui_hide();   // 隱藏 Assist Menu
            SET_UI(STATE5_WALK_AST);
            break;
        }

        if (!Is_AstMenu_ui_show()) {
            AstMenu_ui_hide();   // 隱藏 Assist Menu
            SET_UI(STATE4_RIDING);
        }

        if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_MENU) { // ASSIST MENU 馬上切過去 Menu
            if (get_SG_RemoteDisplayDataPage0()->Msg.cfg_typ == cfg_typ) {
                AstMenu_ui_hide();   // 隱藏 Assist Menu
                SET_UI(STATE8_MENU);
            }
            break;
        }
        break;
    }
    case STATE7_POP_UP:
    {
        if (!Is_Pup_Container_ui_show()) {
            if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_CHARGE) {
               Hbb_skip_charging_detected(); // PopUp結束顯示 回到充電模式
               SET_UI(STATE11_CHARGE);
            } else if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_WALK_ASSISTANCE) {
               SET_UI(STATE5_WALK_AST);     // Popup結束 繼續顯示 Walk Assist
            } else {
                if (Is_Eshft_ui_show()) {
                    SET_UI(STATE13_ESHIFT); // Popup結束 繼續顯示E-shift
                } else {
                    SET_UI(STATE4_RIDING);
                }
            }
        }

        static uint8_t di_mod_chk;
        if (di_mod_chk != m_ebike->systemStatus.displayMode) { // WALK_ASSIST -> NULL  (Pup顯示中, 但是SG助推模式已經結束)
            if (di_mod_chk == DISPLAY_MODE_WALK_ASSISTANCE && m_ebike->systemStatus.displayMode == DISPLAY_MODE_NULL) {
                WalkAst_ui_hide();   // 隱藏 Walk Assist 頁面
                Tbar_ui_show(0);     // 顯示 Top Bar
                RidingData_show();   // 顯示 Riding Data
            }
            di_mod_chk = m_ebike->systemStatus.displayMode;
        }

        break;
    }
    case STATE9_SHUTDOWN:
    {
        if (Is_Vbb_Image_loading_finished() == 1) {
            Wlcm_hide();        // 隱藏 Welcome Screen
            Pup_hide();         // 隱藏 Pop up
            RidingData_hide();  // 隱藏 Riding Data
            Tbar_ui_hide();     // 隱藏 Top Bar
            AstMenu_ui_hide();  // 隱藏 Assist Menu
            WalkAst_ui_hide();  // 隱藏 Walk Assist 頁面
            Slf_ui_hide();      // 隱藏 Menu 頁面
            Hbb_hide();         // 隱藏 Charging頁面
            Eshft_ui_hide();    // 隱藏 Eshift
            Elok_hide();        // 隱藏 E-Lock
            StartupTPMS_hide(); // 隱藏 TPMS Startup
            Etb_ui_hide();      // 隱藏 E-tube

            set_AstBG_ui_level(0); // 關機固定顯示 OFF 顏色
            if (Is_Vbb_show_static_finished() == 1) {  // 電量已經顯示1.66秒
                Vbb_hide();         // 隱藏 Verticak Battery Bar
                Shutdown_ui_process();
                Shutdown_ui_show();
            }
        }
        break;
    }
    case STATE8_MENU:
    {
        if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_NULL) {
            Slf_ui_hide();        // 隱藏 Menu 頁面
            SET_UI(STATE4_RIDING);
        }

        if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_LOCKED || m_ebike->systemStatus.displayMode == DISPLAY_MODE_PIN_ENTRY || m_ebike->systemStatus.displayMode == DISPLAY_MODE_INCORRECT_PIN) {
            SET_UI(STATE14_ELOCK);
        }

        if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_LOCK_COUNTDOWN) {
            SET_UI(STATE15_COUNTDOWN);
        }

        break;
    }
    case STATE10_PTC:
    {
        PTC_ui_Process();
        break;
    }
    case STATE11_CHARGE:
    {
        // 避免關機到一半插上充電器
        Shutdown_ui_hide(); // 隱藏 See you 

        // ========================= Assist Background UI ============================================
        set_AstBG_ui_level(6); // 充電 固定顯示 AUTO顏色背景
        // ========================= Assist Background UI ============================================

        // ============ Horizontal Battery Bar =================================================================
        Hbb_charging(battLevel_main, battLevel_sub, mbs_chk, sbs_chk, 6); // 充電 固定顯示 AUTO顏色 字體 & 跑馬dot動畫

        if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_NULL) {
             SET_UI(STATE4_RIDING);
        }
        // ============ Horizontal Battery Bar =================================================================

        // 充電中 跳PopUp
        if (Is_Pup_Container_ui_show()) {
            SET_UI(STATE7_POP_UP);
        }

        // 充電器拔掉 回到上鎖狀態
        if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_LOCKED || m_ebike->systemStatus.displayMode == DISPLAY_MODE_PIN_ENTRY || m_ebike->systemStatus.displayMode == DISPLAY_MODE_INCORRECT_PIN) {
            SET_UI(STATE14_ELOCK);
        }

        break;
    }
    case STATE12_NOSCREEN:
    {
        if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_SHUTDOWN) {  // 假關機
            ituWidgetSetVisible(Ast_BG_Sprite, false);
            Wlcm_hide();        // 隱藏 Welcome Screen
            Vbb_hide();         // 隱藏 Verticak Battery Bar
            Pup_hide();         // 隱藏 Pop up
            RidingData_hide();  // 隱藏 Riding Data
            Tbar_ui_hide();     // 隱藏 Top Bar
            AstMenu_ui_hide();  // 隱藏 Assist Menu
            WalkAst_ui_hide();  // 隱藏 Walk Assist 頁面
            Slf_ui_hide();      // 隱藏 Menu 頁面
            Hbb_hide();         // 隱藏 Charging頁面
            Shutdown_ui_hide(); // 隱藏 See you
            Eshft_ui_hide();    // 隱藏 Eshift
            Elok_hide();        // 隱藏 E-Lock
        } else {
            if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_CHARGE) {
                Hbb_skip_charging_detected(); // 假關機回到充電模式 跳過偵測2秒
                SET_UI(STATE11_CHARGE);
            } else {
                SET_UI(STATE4_RIDING);
            }
            ituWidgetSetVisible(Ast_BG_Sprite, true);
        }
        break;
    }
    case STATE13_ESHIFT:
    {
        Eshft_Layer_init();

        if (Is_Pup_Container_ui_show()) {
            SET_UI(STATE7_POP_UP);        // E-SHIFT畫面 跳PopUp
        }

        if (Is_AstMenu_ui_show()) {
            SET_UI(STATE6_AST_MENU);       // E-SHIFT畫面 切換助力
        }

        if (!Is_Eshft_ui_show()) {         // E-SHIFT畫面 顯示結束回到 Riding
            if (!Is_AstMenu_ui_show()) {   // 且 助力切換顯示結束
                SET_UI(STATE4_RIDING);
            }
        }

        if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_MENU) { // ASSIST MENU 馬上切過去 Menu
            if (get_SG_RemoteDisplayDataPage0()->Msg.cfg_typ == cfg_typ) {
                Eshft_ui_hide();    // 隱藏 Eshift
                SET_UI(STATE8_MENU);
            }
            break;
        }

        break;
    }
    case STATE14_ELOCK:
    {

        AstMenu_ui_hide();

        // 動作警報狀態改變偵測
        if (elock.unlock_show_cnt == 0) {
            if (elock.elok_alms_chk != get_SG_ElockInfo()->Msg.elok_alms) {
                elock.elok_alms_chk = get_SG_ElockInfo()->Msg.elok_alms;

                if (get_SG_ElockInfo()->Msg.elok_alms == 1) {
                    Elok_Motion_Alarm_Show();
                } else if (get_SG_ElockInfo()->Msg.elok_alms == 0) {
                    Elok_Motion_Alarm_Hide();
                }
            }
        }

        // ================== di_mod =============================================
        if (elock.unlock_show_cnt == 0) {
            if (elock.di_mod_chk != m_ebike->systemStatus.displayMode) {
                elock.di_mod_chk = m_ebike->systemStatus.displayMode;

                if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_LOCKED) {
                    Elok_Incorrect_PIN_Hide();
                }

                if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_INCORRECT_PIN) {
                    Elok_Incorrect_PIN_Show();
                }

                if (get_SG_RemoteDisplayDataPage0()->Msg.cfg_typ == cfg_typ || get_SG_RemoteDisplayDataPage0()->Msg.cfg_typ == 0) {
                    if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_PIN_ENTRY) {
                        Slf_ui_hide_with_delay(0);
                        SET_UI(STATE16_PIN_ENTRY);
                        elock.elok_alms_chk = 0xFF;
                        elock.di_mod_chk = 0xFF;
                    }
                }

                if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_NULL) {   // 準備回 Riding Mode
                    if (get_SG_ElockInfo()->Msg.elok_st == 0) { // 兼容E-Tube畫面->E-Lock畫面  加碼判斷  0x1ffd8405 E-lock locked status.
                        Elok_Incorrect_PIN_Reset(); // LV2 隱藏
                        Elok_Motion_Alarm_Hide();   // LV3 隱藏
                        Elok_Unlock_Show();         // 顯示Unlock
                        elock.unlock_show_cnt = 118; // 2 sec
                    }
                }
            }
        }
        // ================== di_mod =============================================

        // 避免 elok_st 與  m_ebike->systemStatus.displayMode 有時間差 double check
        static uint8_t elok_st_chk;
        if (elok_st_chk != get_SG_ElockInfo()->Msg.elok_st) {
            elok_st_chk = get_SG_ElockInfo()->Msg.elok_st;
            // 兼容E-Tube畫面->E-Lock畫面  加碼判斷  0x1ffd8405 E-lock locked status.
            if (get_SG_ElockInfo()->Msg.elok_st == 0 && m_ebike->systemStatus.displayMode == DISPLAY_MODE_NULL) {
                Elok_Incorrect_PIN_Reset(); // LV2 隱藏
                Elok_Motion_Alarm_Hide();   // LV3 隱藏
                Elok_Unlock_Show();         // 顯示Unlock
                elock.unlock_show_cnt = 118; // 2 sec
            }
        }

        if (elock.unlock_show_cnt > 0) { // Unlock 顯示2秒中
            if (elock.unlock_show_cnt == 1) {
                Elok_hide();            // 隱藏 E-Lock
                SET_UI(STATE4_RIDING);
                elock.elok_alms_chk = 0xFF;
                elock.di_mod_chk    = 0xFF;
            }
            elock.unlock_show_cnt--;
        }

        break;
    }
    case STATE15_COUNTDOWN:
    {
        if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_NULL) {
            Slf_ui_hide();        // 隱藏 Menu 頁面
            SET_UI(STATE4_RIDING);
        }

        if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_LOCKED || m_ebike->systemStatus.displayMode == DISPLAY_MODE_PIN_ENTRY || m_ebike->systemStatus.displayMode == DISPLAY_MODE_INCORRECT_PIN) {
            SET_UI(STATE14_ELOCK);
            if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_LOCKED) {
                set_return_delay_cnt(50);    // 倒數計時中，收到SG20  di_mod 變成 DISPLAY_MODE_LOCKED(0x11)  載入鎖Icon這段期間讓它轉圈圈
                set_slf_no_touch_timeout(0); // 不管倒數到幾都強制歸零
            }
        }

        if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_MENU) {
            if (get_SG_RemoteDisplayDataPage0()->Msg.cfg_typ == cfg_typ) {
                SET_UI(STATE8_MENU);
            }
        }

        static uint32_t t_stamp_chk;
        if (t_stamp_chk != get_SG_SensorsTimeStampPage1()->Msg.t_stamp) { // 使用SG20 1FFD8404 Page1 之 Timstamp Trigger 秒數倒數
            t_stamp_chk = get_SG_SensorsTimeStampPage1()->Msg.t_stamp;
            countDown_slf_no_touch_timeout();
        }

        break;
    }
    case STATE16_PIN_ENTRY:
    {
        if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_NULL) {
            SET_UI(STATE14_ELOCK);
            set_return_delay_cnt(50);   // PIN Code輸入中，SG20收到TD解鎖 di_mod 變成 DISPLAY_MODE_NULL(0x00) 這段期間讓它轉圈圈, 不讓使用者繼續輸入PIN
        }

        if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_LOCKED || m_ebike->systemStatus.displayMode == DISPLAY_MODE_INCORRECT_PIN) {
            SET_UI(STATE14_ELOCK);
        }
        break;
    }
    case STATE17_ESHIFT_CAL:
    {
        break;
    }
    }
    // ================ 持續執行 ======================

    // ============== Assist Menu & Background 處理 =================================================== 
    switch (ui) {
    case STATE4_RIDING:
    case STATE6_AST_MENU:
    case STATE13_ESHIFT:
        // ========================= Assist Background UI ============================================
        set_AstBG_ui_level(m_ebike->assistanceStatus.assistLevelLCD); // 處理 Assist Background UI 顯示
        // ========================= Assist Background UI ============================================

        // ================== Assist Menu =============================
        AstMenu_ui_process(m_ebike->assistanceStatus.assistLevelLCD);
        // ================== Assist Menu =============================
        break;
    }

    switch (ui) {
    case STATE14_ELOCK:
    case STATE15_COUNTDOWN:
    case STATE16_PIN_ENTRY:
        // ========================= Assist Background UI ============================================
        set_AstBG_ui_level(m_ebike->assistanceStatus.assistLevelLCD); // 處理 Assist Background UI 顯示
        // ========================= Assist Background UI ============================================
        break;
    }
    // ============== Assist Menu & Background 處理 ===================================================

    // ===================== 處理 Pop Up 頁面 =============================
    switch (ui) {
        case STATE4_RIDING:
        case STATE7_POP_UP:
        case STATE11_CHARGE:
        case STATE13_ESHIFT:
        case STATE5_WALK_AST:
        {
            bool pup_dequeue_enable = false;

            if (get_SG_RemoteDisplayDataPage0()->Msg.cfg_typ == 0) // 不在MENU時, 才執行 Pop up dequeue 
                pup_dequeue_enable = true;

            Pup_ui_process(sys_lang, pup_dequeue_enable); // 處理 Pop Up 頁面
            break;
        }
    }
    // ===================== 處理 Pop Up 頁面 =============================

    if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_SHUTTING_DOWN) {
        SET_UI(STATE9_SHUTDOWN);
    }


    // ================== di_mod ========================================================
    static DisplayModeEnum di_mod_chk;

    if (di_mod_chk != m_ebike->systemStatus.displayMode) {
        di_mod_chk = m_ebike->systemStatus.displayMode;

        size_t count = sizeof(Display_Mode_Strings) / sizeof(Display_Mode_Strings[0]);

        if (m_ebike->systemStatus.displayMode < count) {
            printf("di_mod = %s\n", Display_Mode_Strings[m_ebike->systemStatus.displayMode]);
        }
    }
    // ================== di_mod ========================================================

    //======= 按鈕功能處理 ===========
    switch (ui) {
    case STATE4_RIDING:
    case STATE5_WALK_AST:
    case STATE6_AST_MENU:
    case STATE13_ESHIFT:
#ifdef _WIN32
        navigation_function_test_button_process_debug();
#endif
        ButtonProcess_RIDING();
        break;
    case STATE7_POP_UP:
        ButtonProcess_POPUP();
        break;
    case STATE3_FIRST_USE:
    case STATE8_MENU:
    case STATE15_COUNTDOWN:
    case STATE16_PIN_ENTRY:
    case STATE17_ESHIFT_CAL:
        Slf_ui_process();
        break;
    }
    //======= 按鈕功能處理 ===========

    // 偵測充電模式
    if ( Is_AstMenu_ui_show() == 0) { // 助力切換頁面結束顯示後
        if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_CHARGE) {
            if (GET_UI() > STATE2_BATT_BAR && GET_UI() != STATE7_POP_UP) {
                if (GET_UI() != STATE11_CHARGE) {
                    SET_UI(STATE11_CHARGE);
                }
            }
        }
    }
    
    // 偵測假關機模式
    if (GET_UI() > STATE2_BATT_BAR && GET_UI() != STATE7_POP_UP) {
        if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_SHUTDOWN) {
            if (GET_UI() != STATE12_NOSCREEN) {
                SET_UI(STATE12_NOSCREEN);
            }
        }
    }

    RidingData_hide_delay_process();
    Tbar_ui_hide_delay_process();
    Slf_hide_delay_process();
    Hbb_hide_delay_process();
    Elok_hide_delay_process();

    Elok_ui_process();

    if (L1_Single_Click == 1) {
        L1_Single_Click = 0;
    }

    if (L3_Single_Click == 1) {
        L3_Single_Click = 0;
    }

    if (L2_Single_Click == 1) {
        L2_Single_Click = 0;
    }

    if (R1_Single_Click == 1) {
        R1_Single_Click = 0;
    }

    if (R3_Single_Click == 1) {
        R3_Single_Click = 0;
    }

    if (L1_L3_Combo_Click == 1) {
        L1_L3_Combo_Click = 0;
    }

    if (R1_R3_Combo_Click == 1) {
        R1_R3_Combo_Click = 0;
    }

    if (L2_Double_Click == 1) {
        L2_Double_Click = 0;
    }

    if (PWR_Single_Click == 1) {
        PWR_Single_Click = 0;
    }

    if (rmAir_L1_Single_Click == 1) {
        rmAir_L1_Single_Click = 0;
    }

    if (rmAir_L2_Single_Click == 1) {
        rmAir_L2_Single_Click = 0;
    }

    if (rmAir_L3_Single_Click == 1) {
        rmAir_L3_Single_Click = 0;
    }

    if (rmAir_R1_Single_Click == 1) {
        rmAir_R1_Single_Click = 0;
    }

    if (rmAir_R2_Single_Click == 1) {
        rmAir_R2_Single_Click = 0;
    }

    if (rmAir_R3_Single_Click == 1) {
        rmAir_R3_Single_Click = 0;
    }

    if (rmAir_L1_L2_Combo_Click == 1) {
        rmAir_L1_L2_Combo_Click = 0;
    }

    // =============================================== E-Shifting ============================================================================
    if (get_SG_RemoteDisplayDataPage0()->Msg.cfg_typ == 0) {
        switch (ui) {
            case STATE4_RIDING:
            case STATE6_AST_MENU:
            case STATE7_POP_UP:
            case STATE13_ESHIFT:
                // --------------------  E-Shifting Pop up Process-----------------------------------------------------------------------
                if (m_ebike->eShiftingSystem.activity) {
                    uint8_t show_eshift = 0; // 確認是否需要進入 STATE13_ESHIFT
                    static EShiftingModeEnum w_opm_chk;

                    uint8_t  eshift_en = m_ebike->eShiftingSystem.activity;
                    uint8_t  shift_mode = m_ebike->eShiftingSystem.operationMode;
                    uint16_t r_gear = m_ebike->eShiftingSystem.rear_gearIndex;
                    uint16_t cadence = m_ebike->eShiftingSystem.desiredCadence;

                    static uint16_t r_gear_chk;
                    static uint16_t cadence_chk;
                    bool trigger_ManualShift_popup = true;

                    if (!Is_AstMenu_ui_show()) { // 等Assist Menu顯示結束
                        if (w_opm_chk != m_ebike->eShiftingSystem.operationMode) {
                            // 兼容 App 進行 Shimano E-Shift微調: 當 w_opm 3(adj) -> 2(Manual) 時, 不進行E-Shift模式轉換 Popup
                            if (m_ebike->eShiftingSystem.operationMode == 2 && w_opm_chk == 3) {
                                trigger_ManualShift_popup = false;
                                Eshft_Gear_skipRefresh(r_gear);
                            }
                            w_opm_chk = m_ebike->eShiftingSystem.operationMode;
                            printf("w_opm = %d\n", w_opm_chk);
                            // ======== Pop Up =======================================
                            PopUp_Event_t evt;

                            if (m_ebike->eShiftingSystem.operationMode == 1) {
                                evt.type = EVT_LV3_AutoShift;
                                enqueue_PupEvt(evt);
                                Eshft_data_refresh(); // Show E-Shift Desire Cadence
                                show_eshift = 1;
                            } else if (m_ebike->eShiftingSystem.operationMode == 2) {
                                // 兼容 App 進行 Shimano E-Shift微調: 當 w_opm 3(adj) -> 2(Manual) 時, 不進行E-Shift模式轉換 Popup
                                if (trigger_ManualShift_popup) {
                                    evt.type = EVT_LV3_ManualShift;
                                    enqueue_PupEvt(evt);
                                    Eshft_data_refresh();  // Show E-Shift Current Gear
                                    show_eshift = 1;
                                }
                            }
                            // ======== Pop Up =======================================
                        }

                        if (shift_mode == 1) {          // Auto Shift
                            if (cadence_chk != cadence) {
                                cadence_chk = cadence;
                                show_eshift = 1;
                            }
                        } else if (shift_mode == 2) {   // Manual Shift
                            if (r_gear_chk != r_gear) {
                                r_gear_chk = r_gear;
                                show_eshift = 1;
                            }
                        }

                        if (show_eshift) SET_UI(STATE13_ESHIFT);
                        if (ui != STATE7_POP_UP)
                            Eshft_ui_process(eshift_en, shift_mode, r_gear, cadence, m_ebike->assistanceStatus.assistLevelLCD, sys_lang);
                    }
                } else {
                    Eshft_ui_countdown_handler(); // 優化電變突然斷訊或拔除 E-Shift Popup剛好顯示中會卡住問題
                }
                // --------------------  E-Shifting Pop up Process-----------------------------------------------------------------------
                break;
            default:
                break;
        }
    }
    // =============================================== E-Shifting ============================================================================

    // =================== TPMS =============================================
    if (ui >= STATE4_RIDING) {
        static uint8_t ft_rrs_chk;

        if (get_SG_SensorsTimeStampPage2()->Msg.ft_conn == 0x2) { // Connected
            // 前輪快速洩壓 Front
            if (ft_rrs_chk != get_SG_SensorsTimeStampPage2()->Msg.ft_rrs) {
                ft_rrs_chk = get_SG_SensorsTimeStampPage2()->Msg.ft_rrs;

                // ======== Pop Up =======================================
                PopUp_Event_t evt;

                if (ft_rrs_chk) {
                    evt.type = EVT_LV1_FrontTPMS_rapid_deflation;
                    enqueue_PupEvt(evt);
                }
                // ======== Pop Up =======================================
            }
        }

        // 後輪快速洩壓 Rear
        static uint8_t rt_rrs_chk;

        if (get_SG_SensorsTimeStampPage3()->Msg.rt_conn == 0x2) { // Connected
            if (rt_rrs_chk != get_SG_SensorsTimeStampPage3()->Msg.rt_rrs) {
                rt_rrs_chk = get_SG_SensorsTimeStampPage3()->Msg.rt_rrs;

                // ======== Pop Up =======================================
                PopUp_Event_t evt;

                if (rt_rrs_chk) {
                    evt.type = EVT_LV1_RearTPMS_rapid_deflation;
                    enqueue_PupEvt(evt);
                }
                // ======== Pop Up =======================================
            }
        }

        // 前輪電池電量過低 Front
        static uint8_t ft_tbl_chk;

        if (get_SG_SensorsTimeStampPage2()->Msg.ft_conn == 0x2) { // Connected
            if (ft_tbl_chk != get_SG_SensorsTimeStampPage2()->Msg.ft_tbl) {
                ft_tbl_chk = get_SG_SensorsTimeStampPage2()->Msg.ft_tbl;

                // ======== Pop Up =======================================
                PopUp_Event_t evt;

                if (ft_tbl_chk == 0) {
#if defined(_HMI20_DASH2_)
                    evt.type = EVT_LV2_FrontTPMS_low_battery;
#elif defined(_HMI20_GOMINI_) || defined(_HMI20_EVO3_)
                    evt.type = EVT_LV3_FrontTPMS_low_battery;
#endif
                    enqueue_PupEvt(evt);
                }
                // ======== Pop Up =======================================
            }
        }

        // 前輪電池電量過低 Rear
        static uint8_t rt_tbl_chk;

        if (get_SG_SensorsTimeStampPage3()->Msg.rt_conn == 0x2) { // Connected
            if (rt_tbl_chk != get_SG_SensorsTimeStampPage3()->Msg.rt_tbl) {
                rt_tbl_chk = get_SG_SensorsTimeStampPage3()->Msg.rt_tbl;

                // ======== Pop Up =======================================
                PopUp_Event_t evt;

                if (rt_tbl_chk == 0) {
#if defined(_HMI20_DASH2_)
                    evt.type = EVT_LV2_RearTPMS_low_battery;
#elif defined(_HMI20_GOMINI_) || defined(_HMI20_EVO3_)
                    evt.type = EVT_LV3_RearTPMS_low_battery;
#endif
                    enqueue_PupEvt(evt);
                }
                // ======== Pop Up =======================================
            }
        }


        // ============================================= Front TPMS 前輪胎壓警報偵測 ========================================================================
        if (get_SG_SensorsTimeStampPage2()->Msg.ft_conn == 0x2) { // Connected
            uint8_t ft_status = 0; // 0:正常  1:過高  2:過低

            if (get_SG_SensorsTimeStampPage2()->Msg.ft_psi >= get_SG_SensorsTimeStampPage2()->Msg.ft_min && get_SG_SensorsTimeStampPage2()->Msg.ft_psi <= get_SG_SensorsTimeStampPage2()->Msg.ft_max) {   // 前輪胎壓 正常
                ft_status = 0;
            } else if (get_SG_SensorsTimeStampPage2()->Msg.ft_psi > get_SG_SensorsTimeStampPage2()->Msg.ft_max) {
                ft_status = 1;
             } else if (get_SG_SensorsTimeStampPage2()->Msg.ft_psi < get_SG_SensorsTimeStampPage2()->Msg.ft_min) {
                ft_status = 2;
            }

            static uint8_t ft_status_chk;

            if (ft_status_chk != ft_status) {

                if (ft_status == 1) {        // 前輪胎壓過高
                    // ======== Pop Up ===========================
                    PopUp_Event_t evt;
#if defined(_HMI20_DASH2_)
                    evt.type = EVT_LV2_FrontTPMS_pressure_too_high;
#elif defined(_HMI20_GOMINI_) || defined(_HMI20_EVO3_)
                    evt.type = EVT_LV3_FrontTPMS_pressure_too_high;
#endif
                    enqueue_PupEvt(evt);
                    // ======== Pop Up ===========================
                } else if (ft_status == 2) { // 前輪胎壓過低
                    // ======== Pop Up ===========================
                    PopUp_Event_t evt;
#if defined(_HMI20_DASH2_)
                    evt.type = EVT_LV2_FrontTPMS_pressure_too_low;
#elif defined(_HMI20_GOMINI_) || defined(_HMI20_EVO3_)
                    evt.type = EVT_LV3_FrontTPMS_pressure_too_low;
#endif
                    enqueue_PupEvt(evt);
                    // ======== Pop Up ===========================
                }

                ft_status_chk = ft_status;
            }
        }
        // ============================================= Front TPMS 前輪胎壓警報偵測 ========================================================================

        // ============================================= Rear TPMS 後輪胎壓警報偵測 ========================================================================
        if (get_SG_SensorsTimeStampPage3()->Msg.rt_conn == 0x2) { // Connected
            uint8_t rt_status = 0; // 0:正常  1:過高  2:過低

            if (get_SG_SensorsTimeStampPage3()->Msg.rt_psi >= get_SG_SensorsTimeStampPage3()->Msg.rt_min && get_SG_SensorsTimeStampPage3()->Msg.rt_psi <= get_SG_SensorsTimeStampPage3()->Msg.rt_max) {   // 前輪胎壓 正常
                rt_status = 0;
            } else if (get_SG_SensorsTimeStampPage3()->Msg.rt_psi > get_SG_SensorsTimeStampPage3()->Msg.rt_max) {
                rt_status = 1;
            } else if (get_SG_SensorsTimeStampPage3()->Msg.rt_psi < get_SG_SensorsTimeStampPage3()->Msg.rt_min) {
                rt_status = 2;
            }

            static uint8_t rt_status_chk;

            if (rt_status_chk != rt_status) {

                if (rt_status == 1) {        // 後輪胎壓過高
                    // ======== Pop Up ===========================
                    PopUp_Event_t evt;
#if defined(_HMI20_DASH2_)
                    evt.type = EVT_LV2_RearTPMS_pressure_too_high;
#elif defined(_HMI20_GOMINI_) || defined(_HMI20_EVO3_)
                    evt.type = EVT_LV3_RearTPMS_pressure_too_high;
#endif
                    enqueue_PupEvt(evt);
                    // ======== Pop Up ===========================
                } else if (rt_status == 2) { // 後輪胎壓過低
                    // ======== Pop Up ===========================
                    PopUp_Event_t evt;
#if defined(_HMI20_DASH2_)
                    evt.type = EVT_LV2_RearTPMS_pressure_too_low;
#elif defined(_HMI20_GOMINI_) || defined(_HMI20_EVO3_)
                    evt.type = EVT_LV3_RearTPMS_pressure_too_low;
#endif
                    enqueue_PupEvt(evt);
                    // ======== Pop Up ===========================
                }

                rt_status_chk = rt_status;
            }
        }
        // ============================================= Rear TPMS 後輪胎壓警報偵測 ========================================================================

    }
    // =================== TPMS =============================================

#if defined(_HMI20_EVO3_)
    // ======== EXIT MENU Delay ============
    ExitMenuProcess();
    // ======== EXIT MENU Delay ============
#endif

    // ============ Loading Layer 15 ============================
    if (ui >= STATE4_RIDING && ui != STATE9_SHUTDOWN) {
        if (get_return_delay_cnt() > 6) {
            Ld_show(m_ebike->assistanceStatus.assistLevelLCD);
        } else {
            Ld_hide();
        }
        Ld_ui_process(m_ebike->assistanceStatus.assistLevelLCD);
    }

    if (ui == STATE14_ELOCK) {   // 上鎖後 隱藏轉圈圈
        set_return_delay_cnt(0);
    }
    // ============ Loading Layer 15 ============================

    // ------------------------ Shimano E-Shift E-Tube Isolation mode ----------------------------------
    if (GET_UI() != STATE1_WELCOM && GET_UI() != STATE2_BATT_BAR &&  GET_UI() != STATE18_STARTUP_TPMS) {
        if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_ESHIFT_ETUBE_ISOLATION) {
            if (Is_ETB_ui_show() == false) Etb_ui_show();
        } else {
            if (Is_ETB_ui_show() == true) Etb_ui_hide();
        }
    }
    // ------------------------ Shimano E-Shift E-Tube Isolation mode ----------------------------------

    return true;
}
