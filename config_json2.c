#include "scene.h"
#include "json.h"

// ================================================================================================================
// ==================== Product Info Area ==========================================
#include "nor/mmp_nor.h"
#include "ite/ug.h"
#include <string.h>

// #define NOR_FLASH_DEBUG

#define MAIN_STROAGE_2_ADDRESS 0x220000
#define BACKUP_STROAGE_2_ADDRESS 0x230000

#define BUFFER_2_SIZE 0x10000      // 64KB
#define MAX_HEADER_2_SIZE 0x10000  // 64KB

#define CHECKSUM_2_SIZE sizeof(uint32_t)
#define LENGTH_2_SIZE sizeof(uint16_t)

// =============== CHECKSUM simple =========================
uint32_t simple_checksum_2(const uint8_t *data, size_t len) {
    uint32_t checksum = 0;

    for (size_t i = 0; i < len; i++) {
        checksum += data[i];
    }

    return checksum;
}
// =============== CHECKSUM simple =========================

void write_with_checksum_2(uint8_t *buffer, uint8_t *data, uint32_t len) {
    if (len > (BUFFER_2_SIZE - CHECKSUM_2_SIZE - LENGTH_2_SIZE)) {
#ifdef NOR_FLASH_DEBUG
        printf("Data is too large to fit in the buffer.\n");
#endif
        return;
    }

    memcpy(buffer, &len, LENGTH_2_SIZE);
    memcpy(buffer + LENGTH_2_SIZE, data, len);

    uint32_t checksum = simple_checksum_2(buffer, len + LENGTH_2_SIZE);

#ifdef NOR_FLASH_DEBUG
    printf("checksum: 0x%X ", checksum);
#endif

    memcpy(buffer + (BUFFER_2_SIZE - CHECKSUM_2_SIZE), &checksum, CHECKSUM_2_SIZE);
}

uint8_t verify_checksum_2(uint8_t *buffer, uint32_t len) {
    uint32_t checksum;
    uint32_t checksum_chk;

    memcpy(&checksum, buffer + (BUFFER_2_SIZE - CHECKSUM_2_SIZE), CHECKSUM_2_SIZE);

    checksum_chk = simple_checksum_2(buffer, len - CHECKSUM_2_SIZE);

#ifdef NOR_FLASH_DEBUG
    printf("cksm: 0x%X, _chk: 0x%X ", checksum, checksum_chk);
#endif

    return checksum == checksum_chk;
}

uint8_t norflash_main_storage_2_check() {
#ifdef NOR_FLASH_DEBUG
    printf("(1.) [check] <main> : ");
#endif

    uint8_t  ret      = 0;
    SPI_PORT spi_port = SPI_0;
    SPI_CSN  spi_csn  = SPI_CSN_0;

    norflash_initial();

    // ================== Main Storage =======================================================
    uint8_t *main_buffer;

    main_buffer = calloc(BUFFER_2_SIZE, sizeof(uint8_t));

#ifdef _WIN32
#else
    nor_flash_read(MAIN_STROAGE_2_ADDRESS, main_buffer, BUFFER_2_SIZE);
#endif

    // Verify checksum in main buffer
    if (verify_checksum_2(main_buffer, BUFFER_2_SIZE)) {
#ifdef NOR_FLASH_DEBUG
        printf("[O]\n");
#endif
        ret = 1;
    }
    else {
#ifdef NOR_FLASH_DEBUG
        printf("[X]\n");
#endif
    }

    free(main_buffer);
    main_buffer = NULL;
    // ================== Main Storage =======================================================

    return ret;
}

uint8_t norflash_backup_storage_2_check() {
#ifdef NOR_FLASH_DEBUG
    printf("(2.) [check] <backup> : ");
#endif

    uint8_t  ret      = 0;
    SPI_PORT spi_port = SPI_0;
    SPI_CSN  spi_csn  = SPI_CSN_0;

    norflash_initial();

    // ================== Backup Storage =======================================================
    uint8_t *backup_buffer;

    backup_buffer = calloc(BUFFER_2_SIZE, sizeof(uint8_t));

#ifdef _WIN32
#else
    nor_flash_read(BACKUP_STROAGE_2_ADDRESS, backup_buffer, BUFFER_2_SIZE);
#endif

    // Verify checksum in backup buffer
    if (verify_checksum_2(backup_buffer, BUFFER_2_SIZE)) {
#ifdef NOR_FLASH_DEBUG
        printf("[O]\n");
#endif
        ret = 1;
    }
    else {
#ifdef NOR_FLASH_DEBUG
        printf("[X]\n");
#endif
    }

    free(backup_buffer);
    backup_buffer = NULL;
    // ================== Backup Storage =======================================================

    return ret;
}

void norflash_main_storage_2_write(uint8_t *data_buf, uint32_t data_size) {
#ifdef NOR_FLASH_DEBUG
    printf("(3.) [Write] <main> : ");
#endif

    SPI_PORT spi_port = SPI_0;
    SPI_CSN  spi_csn  = SPI_CSN_0;

    norflash_initial();

    if (data_buf != NULL) {
        // printf("data_buf != NULL\n");

        // ================== Main Storage =======================================================
        uint8_t *main_buffer;

        main_buffer = calloc(BUFFER_2_SIZE, sizeof(uint8_t));

        // Write data with checksum to main buffer
        write_with_checksum_2(main_buffer, data_buf, data_size);

#ifdef _WIN32
#else
        NorWrite(spi_port, spi_csn, MAIN_STROAGE_2_ADDRESS, main_buffer, BUFFER_2_SIZE);
#endif

        free(main_buffer);
        main_buffer = NULL;
        // ================== Main Storage =======================================================
    }
    else if (data_buf == NULL) {
        // printf("data_buf == NULL\n");
    }
}

void norflash_backup_storage_2_write(uint8_t *data_buf, uint32_t data_size) {
#ifdef NOR_FLASH_DEBUG
    printf("(4.) [Write] <backup> : ");
#endif

    SPI_PORT spi_port = SPI_0;
    SPI_CSN  spi_csn  = SPI_CSN_0;

    norflash_initial();

    if (data_buf != NULL) {
        // printf("data_buf != NULL\n");

        // ================== Backup Storage =======================================================
        uint8_t *backup_buffer;

        backup_buffer = calloc(BUFFER_2_SIZE, sizeof(uint8_t));

        // Write data with checksum to backup buffer
        write_with_checksum_2(backup_buffer, data_buf, data_size);

#ifdef _WIN32
#else
        NorWrite(spi_port, spi_csn, BACKUP_STROAGE_2_ADDRESS, backup_buffer, BUFFER_2_SIZE);
#endif

        free(backup_buffer);
        backup_buffer = NULL;
    }
    else if (data_buf == NULL) {
        // printf("data_buf == NULL\n");
    }
    // ================== Backup Storage =======================================================
}

void norflash_main_storage_2_backup() {
#ifdef NOR_FLASH_DEBUG
    printf("(5.) [Copy] <main->backup> : ");
#endif

    SPI_PORT spi_port = SPI_0;
    SPI_CSN  spi_csn  = SPI_CSN_0;

    norflash_initial();

    // ================== Backup Main Storage =======================================================
    uint8_t *main_buffer;

    main_buffer = calloc(BUFFER_2_SIZE, sizeof(uint8_t));

#ifdef _WIN32
#else
    nor_flash_read(MAIN_STROAGE_2_ADDRESS, main_buffer, BUFFER_2_SIZE);
#endif

    // Verify checksum in backup buffer
    if (verify_checksum_2(main_buffer, BUFFER_2_SIZE)) {
#ifdef NOR_FLASH_DEBUG
        printf("[O]\n");
#endif

#ifdef _WIN32
#else
        NorWrite(spi_port, spi_csn, BACKUP_STROAGE_2_ADDRESS, main_buffer, BUFFER_2_SIZE);
#endif
    }
    else {
#ifdef NOR_FLASH_DEBUG
        printf("[X]\n");
#endif
    }

    free(main_buffer);
    main_buffer = NULL;
    // ================== Backup Main Storage=======================================================
}

void norflash_storage_2_write(uint8_t *data_buf, uint32_t data_size) {
    uint8_t backup, main;

#ifdef NOR_FLASH_DEBUG
    printf("(7.) =============== norflash_storage_2_write ========================\n");
#endif

    backup = norflash_backup_storage_2_check();
    main   = norflash_main_storage_2_check();

    // ==== 如果2個都沒有,先寫backup在寫main =======================
    if (backup == 0 && main == 0) {
        norflash_backup_storage_2_write(data_buf, data_size);
        norflash_main_storage_2_write(data_buf, data_size);
    }

    // ==== 如果backup正常,但是main壞掉了,先寫main再寫backup =======
    if (backup == 1 && main == 0) {
        norflash_main_storage_2_write(data_buf, data_size);
        norflash_backup_storage_2_write(data_buf, data_size);
    }

    // ==== 如果backup壞掉,但是main正常,先將當下的main備分到backup,寫新的main,再更新backup =======
    if (backup == 0 && main == 1) {
        norflash_main_storage_2_backup();
        norflash_main_storage_2_write(data_buf, data_size);
        norflash_backup_storage_2_write(data_buf, data_size);
    }

    // ==== 如果2個都正常,先寫main在寫backup =======================
    if (backup == 1 && main == 1) {
        norflash_main_storage_2_write(data_buf, data_size);
        norflash_backup_storage_2_write(data_buf, data_size);
    }

#ifdef NOR_FLASH_DEBUG
    printf("(7.) =============== norflash_storage_2_write ========================\n");
#endif
}

uint8_t *norflash_storage_2_read() {
#ifdef NOR_FLASH_DEBUG
    printf("(8.) =============== norflash_storage_2_read ========================\n");
#endif

    uint8_t *read_buffer = NULL;
    uint8_t  backup, main;

    backup = norflash_backup_storage_2_check();
    main   = norflash_main_storage_2_check();

    SPI_PORT spi_port = SPI_0;
    SPI_CSN  spi_csn  = SPI_CSN_0;

    uint32_t read_address = 0;
    uint16_t len          = 0;

    norflash_initial();

    if (main == 1 && backup == 1) {
        read_address = MAIN_STROAGE_2_ADDRESS;
    }

    if (main == 1 && backup == 0) {
        read_address = MAIN_STROAGE_2_ADDRESS;
    }

    if (main == 0 && backup == 1) {
        read_address = BACKUP_STROAGE_2_ADDRESS;
    }

    if (main == 0 && backup == 0) {
        return NULL;
    }

    if (read_address) {
#ifdef NOR_FLASH_DEBUG
        printf("(8.) [READ] read_address: 0x%X\n", read_address);
#endif

#ifdef _WIN32
#else
        nor_flash_read(read_address, (uint8_t *)&len, LENGTH_2_SIZE);
#endif

        if (len) {
#ifdef NOR_FLASH_DEBUG
            printf("(8.) [READ] len: %d\n", len);
#endif

            read_buffer = calloc(len + 1, sizeof(uint8_t));
#ifdef _WIN32
#else
            nor_flash_read(read_address + LENGTH_2_SIZE, read_buffer, len);
#endif
        }
    }

#ifdef NOR_FLASH_DEBUG
    printf("(8.) =============== norflash_storage_2_read ========================\n");
#endif

    return read_buffer;
}

// ==================== Product Info Area ==========================================
// ================================================================================================================

// =================================== ConfigJSON2 =========================================================
json_object *ConfigJSON2_RAM = NULL;                   // root obj

void read_ConfigJSON2_FLASH_to_RAM() {
    uint8_t *read_buffer = norflash_storage_2_read();  // 讀取 64K Flash

    if (!read_buffer) {                                // 如果 ConfigJSON2 不存在 建立一個新的
        ConfigJSON2_RAM = json_object_new_object();
    }
    else if (read_buffer) {                            // 如果 ConfigJSON2 已經存在
        ConfigJSON2_RAM = json_tokener_parse(read_buffer);
        free(read_buffer);
    }
}

char *get_StringValue_from_ConfigJSON2_By_KEY(char *key) {
    char *ret_str = NULL;

    if (ConfigJSON2_RAM) {
        json_object *readJObj = json_object_object_get(ConfigJSON2_RAM, key);

        if (readJObj == NULL) {
            // 建立 "<key>" : "NULL"
            json_object *newJObj = json_object_new_string("NULL");
            json_object_object_add(ConfigJSON2_RAM, key, newJObj);

            // 把 ConfigJSON2_RAM 物件 轉成 String
            const char *json_write_buffer = json_object_to_json_string(ConfigJSON2_RAM);

            // ConfigJSON2_RAM 寫進 Flash
            norflash_storage_2_write_async((uint8_t *)json_write_buffer, strlen(json_write_buffer));

            ret_str = strdup(json_object_get_string(newJObj));
            printf("<GET> [new] => %s : %s\n", key, ret_str);
        }
        else if (readJObj) {
            ret_str = strdup(json_object_get_string(readJObj));
            printf("<GET> [read] => %s : %s\n", key, ret_str);
        }
    }

    return ret_str;
}

void update_StringValue_to_ConfigJSON2_By_KEY(char *key, char *string) {
    char *old_str    = NULL;
    char *update_str = NULL;

    if (ConfigJSON2_RAM) {
        json_object *readJObj = json_object_object_get(ConfigJSON2_RAM, key);

        if (readJObj == NULL) {
            // 建立 "<key>" : "<string>"
            json_object *newJObj;
            if (string == NULL)
                newJObj = json_object_new_string("NULL");
            else
                newJObj = json_object_new_string(string);
            json_object_object_add(ConfigJSON2_RAM, key, newJObj);

            // 把 ConfigJSON2_RAM 物件 轉成 String
            const char *json_write_buffer = json_object_to_json_string(ConfigJSON2_RAM);

            // ConfigJSON2_RAM 寫進 Flash
            norflash_storage_2_write_async((uint8_t *)json_write_buffer, strlen(json_write_buffer));

            update_str = strdup(json_object_get_string(newJObj));
            printf("<UPDATE> [new] => %s : %s\n", key, update_str);

            free(update_str);
            update_str = NULL;
        }
        else if (readJObj) {
            old_str = strdup(json_object_get_string(readJObj));

            if (old_str) {
                if (strcasecmp(old_str, string) == 0) {
                    // printf("<UPDATE>  {%s : %s}  No Change ^.^\n", key, old_str);
                    printf("<UPDATE>  {%s}  No Change ^.^\n", key);
                }
                else {
                    // 更新 "<key>" : "<string>"
                    if (string == NULL)
                        json_object_set_string(readJObj, "NULL");
                    else
                        json_object_set_string(readJObj, string);

                    // 把 ConfigJSON2_RAM 物件 轉成 String
                    const char *json_write_buffer = json_object_to_json_string(ConfigJSON2_RAM);

                    // ConfigJSON2_RAM 寫進 Flash
                    norflash_storage_2_write_async((uint8_t *)json_write_buffer, strlen(json_write_buffer));

                    update_str = strdup(json_object_get_string(readJObj));
                    printf("<UPDATE> [change] {%s : %s => %s} \n", key, old_str, update_str);

                    free(update_str);
                    update_str = NULL;
                }
                free(old_str);
                old_str = NULL;
            }
        }
    }
}

int get_BooleanValue_from_ConfigJSON2_By_KEY(char *key) {
    int ret = -1;

    if (ConfigJSON2_RAM) {
        json_object *readJObj = json_object_object_get(ConfigJSON2_RAM, key);

        if (readJObj == NULL) {
            // 建立 "<key>" : false
            json_object *newJObj = json_object_new_boolean(false);
            json_object_object_add(ConfigJSON2_RAM, key, newJObj);

            // 把 ConfigJSON2_RAM 物件 轉成 String
            const char *json_write_buffer = json_object_to_json_string(ConfigJSON2_RAM);

            // ConfigJSON2_RAM 寫進 Flash
            norflash_storage_2_write_async((uint8_t *)json_write_buffer, strlen(json_write_buffer));

            ret = json_object_get_boolean(newJObj);
            printf("<GET> [new] => %s : %d\n", key, ret);
        }
        else if (readJObj) {
            ret = json_object_get_boolean(readJObj);
            printf("<GET> [read] => %s : %d\n", key, ret);
        }
    }

    return ret;
}

void update_BooleanValue_to_ConfigJSON2_By_KEY(char *key, int sw) {
    int old_sw    = -1;
    int update_sw = -1;

    if (ConfigJSON2_RAM) {
        json_object *readJObj = json_object_object_get(ConfigJSON2_RAM, key);

        if (readJObj == NULL) {
            // 建立 "<key>" : sw
            json_object *newJObj = json_object_new_boolean(sw);
            json_object_object_add(ConfigJSON2_RAM, key, newJObj);

            // 把 ConfigJSON2_RAM 物件 轉成 String
            const char *json_write_buffer = json_object_to_json_string(ConfigJSON2_RAM);

            // ConfigJSON2_RAM 寫進 Flash
            norflash_storage_2_write_async((uint8_t *)json_write_buffer, strlen(json_write_buffer));

            update_sw = json_object_get_boolean(newJObj);
            printf("<UPDATE> [new] => %s : %d\n", key, update_sw);
        }
        else if (readJObj) {
            old_sw = json_object_get_boolean(readJObj);

            if (old_sw != -1) {
                if (old_sw == sw) {
                    // printf("<UPDATE>  {%s : %d}  No Change ^.^\n", key, old_sw);
                    printf("<UPDATE>  {%s}  No Change ^.^\n", key);
                }
                else {
                    // 更新 "<key>" : <sw>
                    json_object_set_boolean(readJObj, sw);

                    // 把 ConfigJSON2_RAM 物件 轉成 String
                    const char *json_write_buffer = json_object_to_json_string(ConfigJSON2_RAM);

                    // ConfigJSON2_RAM 寫進 Flash
                    norflash_storage_2_write_async((uint8_t *)json_write_buffer, strlen(json_write_buffer));

                    update_sw = json_object_get_boolean(readJObj);
                    printf("<UPDATE> [change] {%s : %d => %d} \n", key, old_sw, update_sw);
                }
            }
        }
    }
}

int get_IntegerValue_from_ConfigJSON2_By_KEY(char *key) {
    int ret = -1;

    if (ConfigJSON2_RAM) {
        json_object *readJObj = json_object_object_get(ConfigJSON2_RAM, key);

        if (readJObj == NULL) {
            // 建立 "<key>" : -1
            json_object *newJObj = json_object_new_int(-1);
            json_object_object_add(ConfigJSON2_RAM, key, newJObj);

            // 把 ConfigJSON2_RAM 物件 轉成 String
            const char *json_write_buffer = json_object_to_json_string(ConfigJSON2_RAM);

            // ConfigJSON2_RAM 寫進 Flash
            norflash_storage_2_write_async((uint8_t *)json_write_buffer, strlen(json_write_buffer));

            ret = json_object_get_int(newJObj);
            printf("<GET> [new] => %s : %d\n", key, ret);
        }
        else if (readJObj) {
            ret = json_object_get_int(readJObj);
            printf("<GET> [read] => %s : %d\n", key, ret);
        }
    }

    return ret;
}

void update_IntegerValue_to_ConfigJSON2_By_KEY(char *key, int value) {
    int old_value    = -1;
    int update_value = -1;

    if (ConfigJSON2_RAM) {
        json_object *readJObj = json_object_object_get(ConfigJSON2_RAM, key);

        if (readJObj == NULL) {
            // 建立 "<key>" : value
            json_object *newJObj = json_object_new_int(value);
            json_object_object_add(ConfigJSON2_RAM, key, newJObj);

            // 把 ConfigJSON2_RAM 物件 轉成 String
            const char *json_write_buffer = json_object_to_json_string(ConfigJSON2_RAM);

            // ConfigJSON2_RAM 寫進 Flash
            norflash_storage_2_write_async((uint8_t *)json_write_buffer, strlen(json_write_buffer));

            update_value = json_object_get_int(newJObj);
            printf("<UPDATE> [new] => %s : %d\n", key, update_value);
        }
        else if (readJObj) {
            old_value = json_object_get_int(readJObj);

            if (old_value == value) {
                // printf("<UPDATE>  {%s : %d}  No Change ^.^\n", key, old_value);
                printf("<UPDATE>  {%s}  No Change ^.^\n", key);
            }
            else {
                // 更新 "<key>" : <value>
                json_object_set_int(readJObj, value);

                // 把 ConfigJSON2_RAM 物件 轉成 String
                const char *json_write_buffer = json_object_to_json_string(ConfigJSON2_RAM);

                // ConfigJSON2_RAM 寫進 Flash
                norflash_storage_2_write_async((uint8_t *)json_write_buffer, strlen(json_write_buffer));

                update_value = json_object_get_int(readJObj);
                printf("<UPDATE> [change] {%s : %d => %d} \n", key, old_value, update_value);
            }
        }
    }
}
// =================================== ConfigJSON2 =========================================================

void nor_flash_erase_pia2() {
    SPI_PORT spi_port = SPI_0;
    SPI_CSN  spi_csn  = SPI_CSN_0;

#ifdef _WIN32
#else
    NorInitial(spi_port, spi_csn);
    NorErase(spi_port, spi_csn, MAIN_STROAGE_2_ADDRESS, BUFFER_2_SIZE + MAX_HEADER_2_SIZE);
#endif

    printf("nor_flash_erase_pia2!\n");
}

// ======================== flash_write_task_2 ==================================
#define FLASH_WRITE_TASK_2_STACK_SIZE 4096

void norflash_storage_2_write_async(uint8_t *data_buf, uint32_t data_size) {
    FLASH_WRITE_Event_t evt;

    evt.sync_data_size = data_size;
    evt.sync_data_buf  = calloc(data_size, sizeof(uint8_t));
    memcpy(evt.sync_data_buf, data_buf, data_size);

    enqueue_flash_write_Evt_2(evt);
}

void *flash_write_task_2(void *arg) {
    initFlashWriteEvtFIFO_2();

    while (1) {
        FLASH_WRITE_Event_t evt;

        while (get_flash_write_evt_2_cnt() > 0) {  // 當發現累積多個需要寫入的 flash write evt
            evt = dequeue_flash_write_Evt_2();

            if (evt.sync_data_buf != NULL) {
                if (get_flash_write_evt_2_cnt() == 0) {  // 直接連續 dequeue 至最後一個 evt 進行寫入
                    norflash_storage_2_write(evt.sync_data_buf, evt.sync_data_size);
                    printf("norflash_storage_2_write() size:%d!\n", evt.sync_data_size);
                }

                free(evt.sync_data_buf);
                evt.sync_data_buf  = NULL;
                evt.sync_data_size = 0;
            }
        }

        usleep(500000);  // 500ms
    }
}

void create_flash_write_task_2() {
    pthread_t      task;
    pthread_attr_t attr;

    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    pthread_attr_setstacksize(&attr, FLASH_WRITE_TASK_2_STACK_SIZE);
    pthread_create(&task, &attr, flash_write_task_2, NULL);
}
// ======================== flash_write_task_2 ==================================

// ============================ FLASH_WRITE FIFO =======================================
pthread_mutex_t flash_write_fifo_2_mutex = PTHREAD_MUTEX_INITIALIZER;

// flash write event FIFO Instance define
static FLASH_WRITE_FIFO_t flash_write_evt_Fifo_2 = {0};

// flash write event count
uint8_t get_flash_write_evt_2_cnt() {
    return flash_write_evt_Fifo_2.count;
}

// Checks if a flash write FIFO is Full.
static int isFull(FLASH_WRITE_FIFO_t *fifo) {
    return fifo->count == FLASH_WRITE_EVT_FIFO_SIZE;
}

// Checks if a flash write FIFO is Empty.
static int isEmpty(FLASH_WRITE_FIFO_t *fifo) {
    return fifo->count == 0;
}

// flash write event FIFO Initial
void initFlashWriteEvtFIFO_2() {
    flash_write_evt_Fifo_2.front = 0;
    flash_write_evt_Fifo_2.rear  = -1;
    flash_write_evt_Fifo_2.count = 0;
}

// flash write event FIFO Enqueue
void enqueue_flash_write_Evt_2(FLASH_WRITE_Event_t evt) {
    static uint8_t full_state;  // (0: Not Full, 1: Full)

    pthread_mutex_lock(&flash_write_fifo_2_mutex);

    if (!isFull(&flash_write_evt_Fifo_2)) {
        flash_write_evt_Fifo_2.rear = (flash_write_evt_Fifo_2.rear + 1) % FLASH_WRITE_EVT_FIFO_SIZE;
        memcpy(&flash_write_evt_Fifo_2.arr[flash_write_evt_Fifo_2.rear], &evt, sizeof(FLASH_WRITE_Event_t));
        flash_write_evt_Fifo_2.count++;
        full_state = 0;
    }
    else {
        if (full_state == 0) {
            full_state = 1;
            // printf("flash write FIFO is full, enqueue operation failed.\n");
        }
    }

    pthread_mutex_unlock(&flash_write_fifo_2_mutex);
}

// flash write event FIFO Dequeue
FLASH_WRITE_Event_t dequeue_flash_write_Evt_2() {
    static uint8_t      empty_state;  // (0: Not Empty, 1: Empty)
    FLASH_WRITE_Event_t ret = {0};

    pthread_mutex_lock(&flash_write_fifo_2_mutex);

    if (!isEmpty(&flash_write_evt_Fifo_2)) {
        memcpy(&ret, &flash_write_evt_Fifo_2.arr[flash_write_evt_Fifo_2.front], sizeof(FLASH_WRITE_Event_t));
        flash_write_evt_Fifo_2.front = (flash_write_evt_Fifo_2.front + 1) % FLASH_WRITE_EVT_FIFO_SIZE;
        flash_write_evt_Fifo_2.count--;
        empty_state = 0;
    }
    else {
        if (empty_state == 0) {
            empty_state = 1;
            // printf("flash write FIFO is empty, dequeue operation failed.\n");
        }
    }

    pthread_mutex_unlock(&flash_write_fifo_2_mutex);

    return ret;
}
// ============================ FLASH_WRITE FIFO =======================================
