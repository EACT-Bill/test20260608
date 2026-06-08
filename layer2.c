#include <assert.h>
#include "scene.h"
#include "gsys_rx_data_decoder.h"
#include "gsys_ebike_data_collection.h"

/* widgets:
Layer2
Svc_Background1
Svc_Ellipsis_Sprite1
Svc_Ellipsis_Sprite1_Icon5
Svc_Ellipsis_Sprite1_Icon4
Svc_Ellipsis_Sprite1_Icon3
Svc_Ellipsis_Sprite1_Icon2
Svc_Ellipsis_Sprite1_Icon1
Svc_ProgressBar1
Svc_Status_Text2
Svc_Mode_Text1
Svc_Main_Icon1
*/
static EBikeDataCollection_t *m_ebike;

ITUText *Svc_Mode_Text1   = NULL;
ITUText *Svc_Status_Text2 = NULL;

ITUProgressBar *Svc_ProgressBar1 = NULL;

uint8_t Is_ServiceMode_ui_show(){

    if (!Layer2) {
        Layer2 = ituSceneFindWidget(&theScene, "Layer2");
        assert("Layer2");
    }

    return ituWidgetIsVisible(Layer2);
}

void Layer2_init(){

    if (!Svc_Mode_Text1) {
        Svc_Mode_Text1 = ituSceneFindWidget(&theScene, "Svc_Mode_Text1");
        assert(Svc_Mode_Text1);
    }
    ituTextSetString_SemiBold(Svc_Mode_Text1, "Service Mode");

    if (!Svc_Status_Text2) {
        Svc_Status_Text2 = ituSceneFindWidget(&theScene, "Svc_Status_Text2");
        assert(Svc_Status_Text2);
    }

    if (!Svc_ProgressBar1) {
        Svc_ProgressBar1 = ituSceneFindWidget(&theScene, "Svc_ProgressBar1");
        assert(Svc_ProgressBar1);
    }

}

bool Layer2_OnEnter(ITUWidget* widget, char* param)
{

    return true;
}

extern uint8_t bootloader_upgrade_pkg;

extern uint8_t trigger_download_finish_gui;
extern uint8_t trigger_download_failed_gui;

extern uint8_t waiting_for_storage;

extern uint8_t fileTransferProgress;

extern uint8_t brand_chk;

// ====================== Check In SG Recovery Mode ========================
void Check_Recovery_Mode(){

    static uint8_t di_mod_chk;

    // Update m_ebike and get E-Bike Information
    m_ebike = get_eBikeDataCollection();

    if (di_mod_chk != m_ebike->systemStatus.displayMode) {
        di_mod_chk = m_ebike->systemStatus.displayMode;

        if (m_ebike->systemStatus.displayMode == DISPLAY_MODE_RECOVERY) {
            ituTextSetString_SemiBold(Svc_Mode_Text1, "Recovery");
        } else {
            ituTextSetString_SemiBold(Svc_Mode_Text1, "Service Mode");
        }
    }
}
// ====================== Check In SG Recovery Mode ========================

bool Layer2_OnTimer(ITUWidget* widget, char* param)
{

    static uint8_t back_to_idle_delay_cnt;

    // ============= Check In Service Mode ====================
    static uint8_t ServiceMode_visible_chk;
    uint8_t ServiceMode_visible_now = Is_ServiceMode_ui_show();

    if (ServiceMode_visible_chk != ServiceMode_visible_now) {
        ServiceMode_visible_chk = ServiceMode_visible_now;

        if (ServiceMode_visible_chk) {

            printf("Service Mode OnEnter\n");

            Layer2_init();
            ituTextSetString(Svc_Status_Text2, "");
        }
    }
    // ============= Check In Service Mode ====================

    Check_Recovery_Mode();

    if (fileTransferProgress > 0) {

        // ======= Downloading 0~100% ==================================
        ituProgressBarSetValue(Svc_ProgressBar1, fileTransferProgress);

        char download_info[100] = {0};

        sprintf(download_info, "Download %d%%", fileTransferProgress);

        ituTextSetString(Svc_Status_Text2, download_info);
        // ======= Downloading 0~100% ==================================

    } else {

        // ======== Back to IDLE =======================
        if (back_to_idle_delay_cnt > 0) {
            if (waiting_for_storage == 0) {
                back_to_idle_delay_cnt--;
            }
        }

        if (back_to_idle_delay_cnt == 1) {
            ituTextSetString(Svc_Status_Text2, "");
            ituProgressBarSetValue(Svc_ProgressBar1, 0);
        }
        // ======== Back to IDLE =======================

    }

    // ======= Download Finished =======================================================
    if (trigger_download_finish_gui == 1) {

        if (back_to_idle_delay_cnt == 0) {

            // Download Finished
            ituTextSetString(Svc_Status_Text2, "Download Finished");
            ituProgressBarSetValue(Svc_ProgressBar1, 0);
            back_to_idle_delay_cnt = 117; // display info 2 second

            trigger_download_finish_gui = 0;
        }

    }
    // ======= Download Finished =======================================================

    // ======= Download Failed ==================================
    if (trigger_download_failed_gui == 1) {

        if (back_to_idle_delay_cnt == 0) {

            // Download Failed
            ituTextSetString(Svc_Status_Text2, "Download Failed");
            ituProgressBarSetValue(Svc_ProgressBar1, 0);
            back_to_idle_delay_cnt = 117;   // display info 2 second

            trigger_download_failed_gui = 0;
        }
    }
    // ======= Download Failed ==================================

    // ================== delay a while and go to bootloader do upgrade Task ==================================
    static uint8_t reboot_delay_cnt;

    if (bootloader_upgrade_pkg == 1) {
        bootloader_upgrade_pkg = 0;

        reboot_delay_cnt = 117;
    }

    if (reboot_delay_cnt > 0) {

        if (reboot_delay_cnt == 1) {
            exit(0);   // [reboot] bootloader will find the D:/ITEPKG03.PKG and do firmware upgrade
        }
        reboot_delay_cnt--;
    }
    // ================== delay a while and go to bootloader do upgrade Task ==================================

    return true;
}

