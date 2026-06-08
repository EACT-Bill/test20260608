#include <assert.h>
#include "scene.h"
#pragma execution_character_set("utf-8")


// ======================== Language ==========================
const char* str_001[NUM_LANGUAGES] = {
    [LANG_EN] = "Welcome",
    [LANG_ZH] = "歡迎",
    [LANG_DE] = "Willkommen",
    [LANG_FR] = "Bienvenue",
    [LANG_ES] = "Bienvenido",
    [LANG_IT] = "Benvenuto",
    [LANG_NL] = "Welkom",
    [LANG_JA] = "ようこそ",
    [LANG_KO] = "환영합니다",
    [LANG_PL] = "Witaj",
};

const char* str_002[NUM_LANGUAGES] = {
    [LANG_EN] = "Select with the up/down button and confirm with the middle key.",
    [LANG_ZH] = "使用上下按鈕選擇，並使用中間鍵確認。",
    [LANG_DE] = "Wählen Sie mit der Auf-/Ab-Taste aus und bestätigen Sie mit der mittleren Taste.",
    [LANG_FR] = "Sélectionnez avec les boutons haut/bas et confirmez avec la touche du milieu.",
    [LANG_ES] = "Seleccione con los botones arriba/abajo y confirme con la tecla del medio.",
    [LANG_IT] = "Seleziona con i pulsanti su/giù e conferma con il tasto centrale.",
    [LANG_NL] = "Selecteer met de omhoog/omlaag-knop en bevestig met de middelste toets.",
    [LANG_JA] = "上下ボタンで選択し、中央ボタンで決定します。",
    [LANG_KO] = "위/아래 버튼으로 선택하고, 가운데 키로 확인하세요.",
    [LANG_PL] = "Wybierz za pomocą przycisków góra/dół i potwierdź przyciskiem środkowym.",
};

const char* str_003[NUM_LANGUAGES] = {
    [LANG_EN] = "Confirm",
    [LANG_ZH] = "確認",
    [LANG_DE] = "Bestätigen",
    [LANG_FR] = "Confirmer",
    [LANG_ES] = "Confirmar",
    [LANG_IT] = "Confermare",
    [LANG_NL] = "Bevestigen",
    [LANG_JA] = "確認",
    [LANG_KO] = "확인하다",
    [LANG_PL] = "Potwierdź",
};

const char* str_004[NUM_LANGUAGES] = {
    [LANG_EN] = "Language",
    [LANG_ZH] = "語言",
    [LANG_DE] = "Sprache",
    [LANG_FR] = "Langue",
    [LANG_ES] = "Idioma",
    [LANG_IT] = "Lingua",
    [LANG_NL] = "Taal",
    [LANG_JA] = "言語",
    [LANG_KO] = "언어",
    [LANG_PL] = "Język",
};

const char* str_005[NUM_LANGUAGES] = {
    [LANG_EN] = "Select your language",
    [LANG_ZH] = "選擇您的語言",
    [LANG_DE] = "Wählen Sie Ihre Sprache",
    [LANG_FR] = "Choisissez votre langue",
    [LANG_ES] = "Elija su idioma",
    [LANG_IT] = "Seleziona la tua lingua",
    [LANG_NL] = "Selecteer je taal",
    [LANG_JA] = "言語を選択してください",
    [LANG_KO] = "언어를 선택하세요",
    [LANG_PL] = "Wybierz swój język",
};

const char* str_018[NUM_LANGUAGES] = {
    [LANG_EN] = "Select Metric (kg, m) or Imperial units (lb, ft).",
    [LANG_ZH] = "選擇公制單位（公斤，公尺）或英制單位（磅，英尺）。",
    [LANG_DE] = "Wählen Sie metrische Einheiten (kg, m) oder imperiale Einheiten (lb, ft).",
    [LANG_FR] = "Sélectionnez les unités métriques (kg, m) ou impériales (lb, ft).",
    [LANG_ES] = "Seleccione unidades métricas (kg, m) o imperiales (lb, ft).",
    [LANG_IT] = "Seleziona unità metriche (kg, m) o imperiali (lb, ft).",
    [LANG_NL] = "Selecteer metrische eenheden (kg, m) of imperiale eenheden (lb, ft).",
    [LANG_JA] = "メートル（kg,m）またはヤード・ポンド（lb,ft）を選択してください。",
    [LANG_KO] = "미터법 (kg, m) 또는 야드파운드법 (lb, ft)을 선택하세요.",
    [LANG_PL] = "Wybierz jednostki metryczne (kg, m) lub imperialne (lb, ft).",
};

const char* str_019[NUM_LANGUAGES] = {
    [LANG_EN] = "Metric",
    [LANG_ZH] = "公制",
    [LANG_DE] = "Metrisch",
    [LANG_FR] = "Métrique",
    [LANG_ES] = "Métrico",
    [LANG_IT] = "Metrico",
    [LANG_NL] = "Metrisch",
    [LANG_JA] = "メートル",
    [LANG_KO] = "미터법",
    [LANG_PL] = "Metryczny",
};

const char* str_020[NUM_LANGUAGES] = {
    [LANG_EN] = "Imperial",
    [LANG_ZH] = "英制",
    [LANG_DE] = "Imperial",
    [LANG_FR] = "impérial",
    [LANG_ES] = "Imperial",
    [LANG_IT] = "Imperiale",
    [LANG_NL] = "Imperiaal",
    [LANG_JA] = "ヤード・ポンド",
    [LANG_KO] = "장엄한",
    [LANG_PL] = "Imperialny",
};

const char* str_026[NUM_LANGUAGES] = {
    [LANG_EN] = "SPEED",
    [LANG_ZH] = "速度",
    [LANG_DE] = "GESCHWINDIGKEIT",
    [LANG_FR] = "VITESSE",
    [LANG_ES] = "VELOCIDAD",
    [LANG_IT] = "VELOCITÀ",
    [LANG_NL] = "SNELHEID",
    [LANG_JA] = "速度",
    [LANG_KO] = "속도",
    [LANG_PL] = "PRĘDKOŚĆ",
};

const char* str_027[NUM_LANGUAGES] = {
    [LANG_EN] = "RANGE",
    [LANG_ZH] = "剩餘里程",
    [LANG_DE] = "RESTREICHWEITE",
    [LANG_FR] = "AUTONOMIE RESTANTE",
    [LANG_ES] = "AUTONOMÍA RESTANTE",
    [LANG_IT] = "AUTONOMIA RIMANENTE",
    [LANG_NL] = "BEREIK",
    [LANG_JA] = "補助残距離",
    [LANG_KO] = "남은 주행 거리",
    [LANG_PL] = "POZOSTAŁY ZASIĘG",
};

const char* str_028[NUM_LANGUAGES] = {
    [LANG_EN] = "DISTANCE",
    [LANG_ZH] = "騎乘距離",
    [LANG_DE] = "FAHRSTRECKE",
    [LANG_FR] = "DISTANCE",
    [LANG_ES] = "DISTANCIA",
    [LANG_IT] = "DISTANZA",
    [LANG_NL] = "AFSTAND",
    [LANG_JA] = "走行距離",
    [LANG_KO] = "주행거리",
    [LANG_PL] = "DYSTANS",
};

const char* str_029[NUM_LANGUAGES] = {
    [LANG_EN] = "TRIP TIME",
    [LANG_ZH] = "行程時間",
    [LANG_DE] = "FAHRZEIT",
    [LANG_FR] = "TEMPS DE TRAJET",
    [LANG_ES] = "TIEMPO DE RUTA",
    [LANG_IT] = "TRIP TIME",
    [LANG_NL] = "REISTIJD",
    [LANG_JA] = "走行時間",
    [LANG_KO] = "주행 시간",
    [LANG_PL] = "CZAS PODRÓŻY",
};

const char* str_030[NUM_LANGUAGES] = {
    [LANG_EN] = "CADENCE",
    [LANG_ZH] = "踏頻",
    [LANG_DE] = "TRITTFREQUENZ",
    [LANG_FR] = "CADENCE",
    [LANG_ES] = "CADENCIA",
    [LANG_IT] = "CADENZA",
    [LANG_NL] = "CADANS",
    [LANG_JA] = "ケイデンス",
    [LANG_KO] = "케이던스",
    [LANG_PL] = "KADENCJA",
};

// str_031 與 str_207 英文相同 Rd頁面 全大寫 使用 "ODO " 後面故意空一個 " "
const char* str_031[NUM_LANGUAGES] = {
    [LANG_EN] = "ODO ",
    [LANG_ZH] = "總里程",
    [LANG_DE] = "GESAMTSTRECKE",
    [LANG_FR] = "ODOMÈTRE",
    [LANG_ES] = "ODÓMETRO",
    [LANG_IT] = "ODOMETRO",
    [LANG_NL] = "ODOMETER",
    [LANG_JA] = "総走行距離",
    [LANG_KO] = "오도미터",
    [LANG_PL] = "LICZNIK KILOMETRÓW",
};

const char* str_032[NUM_LANGUAGES] = {
    [LANG_EN] = "TIME",
    [LANG_ZH] = "時間",
    [LANG_DE] = "UHRZEIT",
    [LANG_FR] = "TEMPS",
    [LANG_ES] = "TIEMPO",
    [LANG_IT] = "ORA",
    [LANG_NL] = "TIJD",
    [LANG_JA] = "時刻",
    [LANG_KO] = "시간",
    [LANG_PL] = "CZAS",
};

const char* str_033[NUM_LANGUAGES] = {
    [LANG_EN] = "CALORIES",
    [LANG_ZH] = "卡路里",
    [LANG_DE] = "KALORIEN",
    [LANG_FR] = "CALORIES",
    [LANG_ES] = "CALORÍAS",
    [LANG_IT] = "CALORIE",
    [LANG_NL] = "CALORIEËN",
    [LANG_JA] = "カロリー",
    [LANG_KO] = "칼로리",
    [LANG_PL] = "KALORIE",
};

const char* str_034[NUM_LANGUAGES] = {
    [LANG_EN] = "ELEVATION",
    [LANG_ZH] = "海拔",
    [LANG_DE] = "HÖHENMETER",
    [LANG_FR] = "ALTITUDE",
    [LANG_ES] = "ALTITUD",
    [LANG_IT] = "ALTITUDINE",
    [LANG_NL] = "HOOGTE",
    [LANG_JA] = "標高",
    [LANG_KO] = "고도",
    [LANG_PL] = "WYSOKOŚĆ",
};

const char* str_035[NUM_LANGUAGES] = {
    [LANG_EN] = "PHONE BATTERY",
    [LANG_ZH] = "手機電量",
    [LANG_DE] = "TELEFON AKKUSTAND",
    [LANG_FR] = "NIVEAU DE BATTERIE DU TÉLÉPHONE",
    [LANG_ES] = "NIVEL DE BATERÍA DEL TELÉFONO",
    [LANG_IT] = "LIVELLO DELLA BATTERIA DEL TELEFONO",
    [LANG_NL] = "BATTERIJ TELEFOON",
    [LANG_JA] = "スマートフォンのバッテリー残量",
    [LANG_KO] = "휴대폰 배터리 수준",
    [LANG_PL] = "POZIOM BATERII TELEFONU",
};

const char* str_036[NUM_LANGUAGES] = {
    [LANG_EN] = "AVG SPEED",
    [LANG_ZH] = "平均速度",
    [LANG_DE] = "Ø GESCHWINDIGKEIT",
    [LANG_FR] = "VITESSE MOYENNE",
    [LANG_ES] = "VELOCIDAD MEDIA",
    [LANG_IT] = "VELOCITÀ MEDIA",
    [LANG_NL] = "GEM. SNELHEID",
    [LANG_JA] = "平均速度",
    [LANG_KO] = "평균속도",
    [LANG_PL] = "ŚR. PRĘDKOŚĆ",
};

const char* str_037[NUM_LANGUAGES] = {
    [LANG_EN] = "AVG CADENCE",
    [LANG_ZH] = "平均踏頻",
    [LANG_DE] = "Ø TRITTFREQUENZ",
    [LANG_FR] = "CADENCE MOYENNE",
    [LANG_ES] = "CADENCIA MEDIA",
    [LANG_IT] = "CADENZA MEDIA",
    [LANG_NL] = "GEM. CADANS",
    [LANG_JA] = "平均ケイデンス",
    [LANG_KO] = "평균 케이던스",
    [LANG_PL] = "ŚR. KADENCJA",
};

const char* str_038[NUM_LANGUAGES] = {
    [LANG_EN] = "POWER",
    [LANG_ZH] = "功率",
    [LANG_DE] = "LEISTUNG",
    [LANG_FR] = "PUISSANCE",
    [LANG_ES] = "POTENCIA",
    [LANG_IT] = "POTENZA",
    [LANG_NL] = "VERMOGEN",
    [LANG_JA] = "パワー",
    [LANG_KO] = "출력",
    [LANG_PL] = "MOC",
};

const char* str_039[NUM_LANGUAGES] = {
    [LANG_EN] = "AVG POWER",
    [LANG_ZH] = "平均功率",
    [LANG_DE] = "Ø LEISTUNG",
    [LANG_FR] = "PUISSANCE MOYENNE",
    [LANG_ES] = "POTENCIA MEDIA",
    [LANG_IT] = "POTENZA MEDIA",
    [LANG_NL] = "GEM. VERMOGEN",
    [LANG_JA] = "平均パワー",
    [LANG_KO] = "평균 출력",
    [LANG_PL] = "ŚR. MOC",
};

const char* str_040[NUM_LANGUAGES] = {
    [LANG_EN] = "TOTAL BATTERY LEVEL",
    [LANG_ZH] = "總電量",
    [LANG_DE] = "AKKUSTAND",
    [LANG_FR] = "NIVEAU TOTAL DE BATTERIE",
    [LANG_ES] = "NIVEL TOTAL DE BATERÍA",
    [LANG_IT] = "LIVELLO TOTALE DELLA BATTERIA",
    [LANG_NL] = "TOTAAL BATTERIJNIVEAU",
    [LANG_JA] = "総バッテリー残量",
    [LANG_KO] = "전체 배터리 수준",
    [LANG_PL] = "CAŁKOWITY POZIOM NAŁADOWANIA AKUMULATORA",
};

const char* str_041[NUM_LANGUAGES] = {
    [LANG_EN] = "MAIN BATTERY LEVEL",
    [LANG_ZH] = "主電量",
    [LANG_DE] = "HAUPTAKKUSTAND",
    [LANG_FR] = "NIVEAU PRINCIPAL DE BATTERIE",
    [LANG_ES] = "NIVEL DE BATERÍA PRINCIPAL",
    [LANG_IT] = "LIVELLO DELLA BATTERIA PRINCIPALE",
    [LANG_NL] = "HOOFDBATTERIJNIVEAU",
    [LANG_JA] = "メインバッテリー残量",
    [LANG_KO] = "메인 배터리 수준",
    [LANG_PL] = "GŁÓWNY POZIOM NAŁADOWANIA AKUMULATORA",
};

const char* str_042[NUM_LANGUAGES] = {
    [LANG_EN] = "SECOND BATTERY LEVEL",
    [LANG_ZH] = "副電量",
    [LANG_DE] = "ZUSATZAKKUSTAND",
    [LANG_FR] = "NIVEAU DE LA SECONDE BATTERIE",
    [LANG_ES] = "NIVEL DE BATERÍA SECUNDARIA",
    [LANG_IT] = "LIVELLO DELLA SECONDA BATTERIA",
    [LANG_NL] = "TWEEDE BATTERIJNIVEAU",
    [LANG_JA] = "サブバッテリー残量",
    [LANG_KO] = "보조 배터리 수준",
    [LANG_PL] = "POZIOM NAŁADOWANIA DRUGIEGO AKUMULATORA",
};

const char* str_043[NUM_LANGUAGES] = {
    [LANG_EN] = "HEART RATE",
    [LANG_ZH] = "心率",
    [LANG_DE] = "HERZFREQUENZ",
    [LANG_FR] = "FRÉQUENCE CARDIAQUE",
    [LANG_ES] = "FRECUENCIA CARDÍACA",
    [LANG_IT] = "FREQUENZA CARDIACA",
    [LANG_NL] = "HARTSLAG",
    [LANG_JA] = "心拍数",
    [LANG_KO] = "심박수",
    [LANG_PL] = "TĘTNO",
};

const char* str_044[NUM_LANGUAGES] = {
    [LANG_EN] = "MAX SPEED",
    [LANG_ZH] = "最大速度",
    [LANG_DE] = "MAX. GESCHWINDIGKEIT",
    [LANG_FR] = "VITESSE MAX",
    [LANG_ES] = "VELOCIDAD MÁXIMA",
    [LANG_IT] = "VELOCITÀ MASSIMA",
    [LANG_NL] = "MAX. SNELHEID",
    [LANG_JA] = "最高速度",
    [LANG_KO] = "최고속도",
    [LANG_PL] = "MAKS. PRĘDKOŚĆ",
};

const char* str_045[NUM_LANGUAGES] = {
    [LANG_EN] = "MAX POWER",
    [LANG_ZH] = "最大功率",
    [LANG_DE] = "MAX. LEISTUNG",
    [LANG_FR] = "PUISSANCE MAX",
    [LANG_ES] = "POTENCIA MÁXIMA",
    [LANG_IT] = "POTENZA MASSIMA",
    [LANG_NL] = "MAX. VERMOGEN",
    [LANG_JA] = "最大パワー",
    [LANG_KO] = "최대 파워",
    [LANG_PL] = "MAKS. MOC",
};

const char* str_046[NUM_LANGUAGES] = {
    [LANG_EN] = "MAX CADENCE",
    [LANG_ZH] = "最大踏頻",
    [LANG_DE] = "MAX. TRITTFREQUENZ",
    [LANG_FR] = "CADENCE MAX",
    [LANG_ES] = "CADENCIA MÁXIMA",
    [LANG_IT] = "CADENZA MASSIMA",
    [LANG_NL] = "MAX CADANS",
    [LANG_JA] = "最大ケイデンス",
    [LANG_KO] = "최대 케이던스",
    [LANG_PL] = "MAKS. KADENCJA",
};

const char* str_047[NUM_LANGUAGES] = {
    [LANG_EN] = "FRONT TIRE",
    [LANG_ZH] = "前胎壓",
    [LANG_DE] = "VORDERREIFEN",
    [LANG_FR] = "PNEU AVANT",
    [LANG_ES] = "NEUMÁTICO DELANTERO",
    [LANG_IT] = "PNEUMATICO ANTERIORE",
    [LANG_NL] = "VOORBAND",
    [LANG_JA] = "フロントタイヤ空気圧",
    [LANG_KO] = "앞타이어",
    [LANG_PL] = "OPONA PRZEDNIA",
};

const char* str_048[NUM_LANGUAGES] = {
    [LANG_EN] = "REAR TIRE",
    [LANG_ZH] = "後胎壓",
    [LANG_DE] = "HINTERREIFEN",
    [LANG_FR] = "PNEU ARRIÈRE",
    [LANG_ES] = "NEUMÁTICO TRASERO",
    [LANG_IT] = "PNEUMATICO POSTERIORE",
    [LANG_NL] = "ACHTERBAND",
    [LANG_JA] = "リアタイヤ空気圧",
    [LANG_KO] = "뒷타이어",
    [LANG_PL] = "OPONA TYLNA",
};

const char* str_057[NUM_LANGUAGES] = {
    [LANG_EN] = "Press and hold the down key",
    [LANG_ZH] = "按住向下鍵",
    [LANG_DE] = "Drücken und halten Sie die Ab-Taste",
    [LANG_FR] = "Appuyez et maintenez la touche basse",
    [LANG_ES] = "Mantenga pulsada la tecla abajo",
    [LANG_IT] = "Premere e tenere premuto il tasto giù",
    [LANG_NL] = "Druk en houd de omlaagtoets ingedrukt",
    [LANG_JA] = "下キーを押し続けてください",
    [LANG_KO] = "아래 키를 길게 누르세요",
    [LANG_PL] = "Naciśnij i przytrzymaj przycisk w dół",
};

const char* str_058[NUM_LANGUAGES] = {
    [LANG_EN] = "Operating",
    [LANG_ZH] = "工作中",
    [LANG_DE] = "In Betrieb",
    [LANG_FR] = "Fonctionnement",
    [LANG_ES] = "Funcionando",
    [LANG_IT] = "Funzionamento",
    [LANG_NL] = "Werken",
    [LANG_JA] = "動作中",
    [LANG_KO] = "작동 중",
    [LANG_PL] = "Działanie…",
};

const char* str_059[NUM_LANGUAGES] = {
    [LANG_EN] = "MOTOR ERROR",
    [LANG_ZH] = "馬達錯誤",
    [LANG_DE] = "MOTORFEHLER",
    [LANG_FR] = "ERREUR MOTEUR",
    [LANG_ES] = "ERROR DE MOTOR",
    [LANG_IT] = "ERRORE DEL MOTORE",
    [LANG_NL] = "MOTORFOUT",
    [LANG_JA] = "モーターエラー",
    [LANG_KO] = "모터 오류",
    [LANG_PL] = "BŁĄD SILNIKA",
};

const char* str_060[NUM_LANGUAGES] = {
    [LANG_EN] = "BATTERY ERROR",
    [LANG_ZH] = "電池錯誤",
    [LANG_DE] = "AKKU",
    [LANG_FR] = "ERREUR BATTERIE",
    [LANG_ES] = "ERROR DE BATERÍA",
    [LANG_IT] = "ERRORE DELLA BATTERIA",
    [LANG_NL] = "BATTERIJFOUT",
    [LANG_JA] = "バッテリーエラー",
    [LANG_KO] = "배터리 오류",
    [LANG_PL] = "BŁĄD AKUMULATORA",
};

const char* str_061[NUM_LANGUAGES] = {
    [LANG_EN] = "COMMUNICATION ERROR",
    [LANG_ZH] = "通訊錯誤",
    [LANG_DE] = "KOMMUNIKATIONSFEHLER",
    [LANG_FR] = "ERREUR DE COMMUNICATION",
    [LANG_ES] = "ERROR DE COMUNICACIÓN",
    [LANG_IT] = "ERRORE DI COMUNICAZIONE",
    [LANG_NL] = "COMMUNICATIEFOUT",
    [LANG_JA] = "通信エラー",
    [LANG_KO] = "통신 오류",
    [LANG_PL] = "BŁĄD KOMUNIKACJI",
};

const char* str_062[NUM_LANGUAGES] = {
    [LANG_EN] = "CONTROLLER ERROR",
    [LANG_ZH] = "控制器錯誤",
    [LANG_DE] = "REGLERFEHLER",
    [LANG_FR] = "ERREUR DU CONTRÔLEUR",
    [LANG_ES] = "ERROR DEL CONTROLADOR",
    [LANG_IT] = "ERRORE DEL CONTROLLER",
    [LANG_NL] = "CONTROLLERFOUT",
    [LANG_JA] = "コントローラーエラー",
    [LANG_KO] = "컨트롤러 오류",
    [LANG_PL] = "BŁĄD STEROWNIKA",
};

const char* str_063[NUM_LANGUAGES] = {
    [LANG_EN] = "DISPLAY ERROR",
    [LANG_ZH] = "顯示器錯誤",
    [LANG_DE] = "DISPLAY",
    [LANG_FR] = "ERREUR D'AFFICHAGE",
    [LANG_ES] = "ERROR DE PANTALLA",
    [LANG_IT] = "ERRORE DEL DISPLAY",
    [LANG_NL] = "DISPLAYFOUT",
    [LANG_JA] = "ディスプレイエラー",
    [LANG_KO] = "디스플레이 오류",
    [LANG_PL] = "BŁĄD WYŚWIETLACZA",
};

const char* str_064[NUM_LANGUAGES] = {
    [LANG_EN] = "SPEED SENSOR ERROR",
    [LANG_ZH] = "速度感測器錯誤",
    [LANG_DE] = "GESCHWINDIGKEITSSENSORFEHLER",
    [LANG_FR] = "ERREUR DU CAPTEUR DE VITESSE",
    [LANG_ES] = "ERROR DEL SENSOR DE VELOCIDAD",
    [LANG_IT] = "ERRORE DEL SENSORE DI VELOCITÀ",
    [LANG_NL] = "SNELHEIDSSENSORFOUT",
    [LANG_JA] = "スピードセンサーエラー",
    [LANG_KO] = "속도 센서",
    [LANG_PL] = "BŁĄD CZUJNIKA PRĘDKOŚCI",
};

const char* str_065[NUM_LANGUAGES] = {
    [LANG_EN] = "MOTOR OVERHEAT",
    [LANG_ZH] = "馬達過熱",
    [LANG_DE] = "MOTOR ÜBERHITZT",
    [LANG_FR] = "SURCHAUFFE DU MOTEUR",
    [LANG_ES] = "SOBRECALENTAMIENTO DEL MOTOR",
    [LANG_IT] = "SURRISCALDAMENTO DEL MOTORE",
    [LANG_NL] = "MOTOR OVERVERHITTEN",
    [LANG_JA] = "モーターの過熱",
    [LANG_KO] = "모터 과열",
    [LANG_PL] = "PRZEGRZANIE SILNIKA",
};

const char* str_066[NUM_LANGUAGES] = {
    [LANG_EN] = "BATTERY LOW TEMPERATURE",
    [LANG_ZH] = "電池低溫",
    [LANG_DE] = "BATTERIE NIEDRIGE TEMPERATUR",
    [LANG_FR] = "TEMPÉRATURE BASSE DE LA BATTERIE",
    [LANG_ES] = "TEMPERATURA BAJA DE LA BATERÍA",
    [LANG_IT] = "TEMPERATURA BATTERIA TROPPO BASSA",
    [LANG_NL] = "BATTERIJ LAGE TEMPERATUUR",
    [LANG_JA] = "バッテリー低温",
    [LANG_KO] = "배터리 저온",
    [LANG_PL] = "NISKA TEMPERATURA AKUMULATORA",
};

const char* str_067[NUM_LANGUAGES] = {
    [LANG_EN] = "E-SHIFT",
    [LANG_ZH] = "E-SHIFT",
    [LANG_DE] = "E-SCHALTUNG",
    [LANG_FR] = "E-SHIFT",
    [LANG_ES] = "E-SHIFT",
    [LANG_IT] = "E-SHIFT",
    [LANG_NL] = "E-SHIFT",
    [LANG_JA] = "E-SHIFT",
    [LANG_KO] = "E-SHIFT",
    [LANG_PL] = "E-SHIFT",
};

const char* str_068[NUM_LANGUAGES] = {
    [LANG_EN] = "Front tire pressure too low",
    [LANG_ZH] = "前輪胎壓過低",
    [LANG_DE] = "Vorderreifen Druck zu niedrig",
    [LANG_FR] = "Pression du pneu avant trop basse",
    [LANG_ES] = "Presión del neumático delantero demasiado baja",
    [LANG_IT] = "Pressione della gomma anteriore troppo bassa",
    [LANG_NL] = "Voorbandspanning te laag",
    [LANG_JA] = "前輪空気圧低圧",
    [LANG_KO] = "앞바퀴 공기압이 너무 낮음",
    [LANG_PL] = "Ciśnienie przedniej opony za niskie",
};

const char* str_069[NUM_LANGUAGES] = {
    [LANG_EN] = "Front tire pressure too high",
    [LANG_ZH] = "前輪胎壓過高",
    [LANG_DE] = "Vorderreifen Druck zu hoch",
    [LANG_FR] = "Pression du pneu avant trop élevée",
    [LANG_ES] = "Presión del neumático delantero demasiado alta",
    [LANG_IT] = "Pressione della gomma anteriore troppo alta",
    [LANG_NL] = "Voorbandspanning te hoog",
    [LANG_JA] = "前輪空気圧高圧",
    [LANG_KO] = "앞바퀴 공기압이 너무 높음",
    [LANG_PL] = "Ciśnienie przedniej opony za wysokie",
};

const char* str_070[NUM_LANGUAGES] = {
    [LANG_EN] = "Rear tire pressure too low",
    [LANG_ZH] = "後輪胎壓過低",
    [LANG_DE] = "Hinterreifen Druck zu niedrig",
    [LANG_FR] = "Pression du pneu arrière trop basse",
    [LANG_ES] = "Presión del neumático trasero demasiado baja",
    [LANG_IT] = "Pressione della gomma posteriore troppo bassa",
    [LANG_NL] = "Lage bandenspanning achteraan",
    [LANG_JA] = "後輪空気圧低圧",
    [LANG_KO] = "뒷바퀴 공기압이 너무 낮음",
    [LANG_PL] = "Ciśnienie tylnej opony za niskie",
};

const char* str_071[NUM_LANGUAGES] = {
    [LANG_EN] = "Rear tire pressure too high",
    [LANG_ZH] = "後輪胎壓過高",
    [LANG_DE] = "Hinterreifen Druck zu hoch",
    [LANG_FR] = "Pression du pneu arrière trop élevée",
    [LANG_ES] = "Presión del neumático trasero demasiado alta",
    [LANG_IT] = "Pressione della gomma posteriore troppo alta",
    [LANG_NL] = "Achterbandspanning te hoog",
    [LANG_JA] = "後輪空気圧高圧",
    [LANG_KO] = "뒷바퀴 공기압이 너무 높음",
    [LANG_PL] = "Ciśnienie tylnej opony za wysokie",
};

const char* str_072[NUM_LANGUAGES] = {
    [LANG_EN] = "Front tire sensor battery low",
    [LANG_ZH] = "前輪胎感測器電池電量低",
    [LANG_DE] = "Reifensensor vorne Batterie niedrig",
    [LANG_FR] = "Batterie du capteur de pression avant faible",
    [LANG_ES] = "Batería del sensor del neumático delantero baja",
    [LANG_IT] = "Batteria del sensore del pneumatico anteriore scarica",
    [LANG_NL] = "Batterij van de voorbandsensor laag",
    [LANG_JA] = "フロントタイヤセンサーの電池残量不足",
    [LANG_KO] = "앞바퀴 센서 배터리 부족",
    [LANG_PL] = "Niski poziom baterii czujnika przedniej opony",
};

const char* str_073[NUM_LANGUAGES] = {
    [LANG_EN] = "Rear tire sensor battery low",
    [LANG_ZH] = "後輪胎感測器電池電量低",
    [LANG_DE] = "Reifensensor hinten Batterie niedrig",
    [LANG_FR] = "Batterie du capteur de pression arrière faible",
    [LANG_ES] = "Batería del sensor del neumático trasero baja",
    [LANG_IT] = "Batteria del sensore del pneumatico posteriore scarica",
    [LANG_NL] = "Batterij van de achterbandsensor laag",
    [LANG_JA] = "リアタイヤセンサーの電池残量不足",
    [LANG_KO] = "뒷바퀴 센서 배터리 부족",
    [LANG_PL] = "Niski poziom baterii czujnika tylnej opony",
};

const char* str_074[NUM_LANGUAGES] = {
    [LANG_EN] = "Auto shift",
    [LANG_ZH] = "自動變速",
    [LANG_DE] = "Automatisches Schalten",
    [LANG_FR] = "Changement automatique",
    [LANG_ES] = "Cambio automático",
    [LANG_IT] = "Cambio automatico",
    [LANG_NL] = "Automatisch schakelen",
    [LANG_JA] = "オートシフト",
    [LANG_KO] = "자동 변속",
    [LANG_PL] = "Automatyczna zmiana biegów",
};

const char* str_075[NUM_LANGUAGES] = {
    [LANG_EN] = "Manual shift",
    [LANG_ZH] = "手動變速",
    [LANG_DE] = "Manuelles Schalten",
    [LANG_FR] = "Changement manuel",
    [LANG_ES] = "Cambio manual",
    [LANG_IT] = "Cambio manuale",
    [LANG_NL] = "Handmatig schakelen",
    [LANG_JA] = "マニュアルシフト",
    [LANG_KO] = "수동 변속",
    [LANG_PL] = "Ręczna zmiana biegów",
};

const char* str_076[NUM_LANGUAGES] = {
    [LANG_EN] = "Straight",
    [LANG_ZH] = "直行",
    [LANG_DE] = "Geradeaus",
    [LANG_FR] = "Tout droit",
    [LANG_ES] = "Todo recto",
    [LANG_IT] = "Dritto",
    [LANG_NL] = "Rechtdoor",
    [LANG_JA] = "真っすぐ",
    [LANG_KO] = "직진",
    [LANG_PL] = "Prosto",
};

const char* str_077[NUM_LANGUAGES] = {
    [LANG_EN] = "Go straight",
    [LANG_ZH] = "繼續直走",
    [LANG_DE] = "Kreisverkehr geradeaus",
    [LANG_FR] = "Continuer tout droit",
    [LANG_ES] = "Ir todo recto",
    [LANG_IT] = "Vai dritto",
    [LANG_NL] = "Ga rechtdoor",
    [LANG_JA] = "直進してください",
    [LANG_KO] = "앞으로 직진",
    [LANG_PL] = "Jedź prosto",
};

const char* str_078[NUM_LANGUAGES] = {
    [LANG_EN] = "Start route",
    [LANG_ZH] = "出發路線",
    [LANG_DE] = "Route starten",
    [LANG_FR] = "Lancer le guidage",
    [LANG_ES] = "Principio de la ruta",
    [LANG_IT] = "Inizia il percorso",
    [LANG_NL] = "Start route",
    [LANG_JA] = "ルート開始",
    [LANG_KO] = "출발 경로",
    [LANG_PL] = "Rozpocznij trasę",
};

const char* str_079[NUM_LANGUAGES] = {
    [LANG_EN] = "Route finished",
    [LANG_ZH] = "路線完成",
    [LANG_DE] = "Zielort erreicht",
    [LANG_FR] = "L'itinéraire est terminé",
    [LANG_ES] = "Final de la ruta",
    [LANG_IT] = "Percorso finito",
    [LANG_NL] = "Bestemming bereikt",
    [LANG_JA] = "ルート終了",
    [LANG_KO] = "경로 완료",
    [LANG_PL] = "Trasa ukończona",
};

const char* str_080[NUM_LANGUAGES] = {
    [LANG_EN] = "Merge",
    [LANG_ZH] = "合併",
    [LANG_DE] = "Einordnen",
    [LANG_FR] = "Rabattez-vous",
    [LANG_ES] = "Repliégate",
    [LANG_IT] = "Unisci",
    [LANG_NL] = "Samenvoegen",
    [LANG_JA] = "合流する",
    [LANG_KO] = "합류",
    [LANG_PL] = "Wjedź na drogę",
};

const char* str_081[NUM_LANGUAGES] = {
    [LANG_EN] = "Fork left",
    [LANG_ZH] = "叉路處向左",
    [LANG_DE] = "Links halten",
    [LANG_FR] = "Bifurquer à gauche",
    [LANG_ES] = "Bifurcación a la izquierda",
    [LANG_IT] = "Forcella sinistra",
    [LANG_NL] = "Schuin links",
    [LANG_JA] = "分岐を左へ",
    [LANG_KO] = "왼쪽 유지",
    [LANG_PL] = "Jedź w lewo na rozwidleniu",
};

const char* str_082[NUM_LANGUAGES] = {
    [LANG_EN] = "Ramp left",
    [LANG_ZH] = "匝道處向左",
    [LANG_DE] = "Links ab",
    [LANG_FR] = "Bretelle à gauche",
    [LANG_ES] = "Rampa a la izquierda",
    [LANG_IT] = "Sali a sinistra",
    [LANG_NL] = "Oprit links",
    [LANG_JA] = "左に傾斜",
    [LANG_KO] = "경사로 좌회전",
    [LANG_PL] = "Zjedź w lewo z drogi",
};

const char* str_083[NUM_LANGUAGES] = {
    [LANG_EN] = "Slight left",
    [LANG_ZH] = "稍向左",
    [LANG_DE] = "Leicht links",
    [LANG_FR] = "Prenez légèrement à gauche",
    [LANG_ES] = "Gira levemente hacia la izquierda",
    [LANG_IT] = "Svolta legggermente a sinistra",
    [LANG_NL] = "Flauw linksaf",
    [LANG_JA] = "わずかに左",
    [LANG_KO] = "약간 왼쪽",
    [LANG_PL] = "Skręć łagodnie w lewo",
};

const char* str_084[NUM_LANGUAGES] = {
    [LANG_EN] = "Turn left",
    [LANG_ZH] = "左轉",
    [LANG_DE] = "Links abbiegen",
    [LANG_FR] = "Tourner à gauche",
    [LANG_ES] = "Gira a la izquierda",
    [LANG_IT] = "Gira a sinistra",
    [LANG_NL] = "Links afslaan",
    [LANG_JA] = "左折してください",
    [LANG_KO] = "좌회전",
    [LANG_PL] = "Skręć w lewo",
};

const char* str_085[NUM_LANGUAGES] = {
    [LANG_EN] = "Sharp left",
    [LANG_ZH] = "向左急轉",
    [LANG_DE] = "Scharf links",
    [LANG_FR] = "Serré à gauche",
    [LANG_ES] = "Colócate a la izquierda",
    [LANG_IT] = "Svolta a sinistra",
    [LANG_NL] = "Scherp links",
    [LANG_JA] = "左へ急カーブ",
    [LANG_KO] = "급 좌회전",
    [LANG_PL] = "Skręć ostro w lewo",
};

const char* str_086[NUM_LANGUAGES] = {
    [LANG_EN] = "Uturn left",
    [LANG_ZH] = "向左迴轉",
    [LANG_DE] = "Links umkehren",
    [LANG_FR] = "Demi-tour à gauche",
    [LANG_ES] = "Media vuelta a la izquierda",
    [LANG_IT] = "Inversione a U a sinistra",
    [LANG_NL] = "U-bocht naar links",
    [LANG_JA] = "左にUターン",
    [LANG_KO] = "좌측 유턴",
    [LANG_PL] = "Zawróć w lewo",
};

const char* str_087[NUM_LANGUAGES] = {
    [LANG_EN] = "Keep left",
    [LANG_ZH] = "保持左側",
    [LANG_DE] = "Links halten",
    [LANG_FR] = "Gardez la gauche",
    [LANG_ES] = "Sigue a la izquierda",
    [LANG_IT] = "Mantieni la sinistra",
    [LANG_NL] = "Links aanhouden",
    [LANG_JA] = "左車線維持",
    [LANG_KO] = "왼쪽 유지",
    [LANG_PL] = "Trzymać się lewej strony",
};

const char* str_088[NUM_LANGUAGES] = {
    [LANG_EN] = "Fork right",
    [LANG_ZH] = "叉路處向右",
    [LANG_DE] = "Rechts halten",
    [LANG_FR] = "Bifurquer à droite",
    [LANG_ES] = "Bifurcación a la derecha",
    [LANG_IT] = "Forcella destra",
    [LANG_NL] = "Schuin rechts",
    [LANG_JA] = "分岐を右へ",
    [LANG_KO] = "오른쪽 유지",
    [LANG_PL] = "Jedź w prawo na rozwidleniu",
};

const char* str_089[NUM_LANGUAGES] = {
    [LANG_EN] = "Ramp right",
    [LANG_ZH] = "匝道處向右",
    [LANG_DE] = "Rechts ab",
    [LANG_FR] = "Bretelle à droite",
    [LANG_ES] = "Rampa a la derecha",
    [LANG_IT] = "Sali a destra",
    [LANG_NL] = "Oprit rechts",
    [LANG_JA] = "右に傾斜",
    [LANG_KO] = "경사로 우회전",
    [LANG_PL] = "Zjedź w prawo z drogi",
};

const char* str_090[NUM_LANGUAGES] = {
    [LANG_EN] = "Slight right",
    [LANG_ZH] = "稍向右",
    [LANG_DE] = "Leicht rechts",
    [LANG_FR] = "Prenez légèrement à droite",
    [LANG_ES] = "Gira levemente hacia la derecha",
    [LANG_IT] = "Svolta leggermente a destra",
    [LANG_NL] = "Flauw rechtsaf",
    [LANG_JA] = "わずかに右",
    [LANG_KO] = "약간 오른쪽",
    [LANG_PL] = "Skręć łagodnie w prawo",
};

const char* str_091[NUM_LANGUAGES] = {
    [LANG_EN] = "Uturn right",
    [LANG_ZH] = "向右迴轉",
    [LANG_DE] = "Rechts umkehren",
    [LANG_FR] = "Tournez à droite",
    [LANG_ES] = "Gira a la derecha",
    [LANG_IT] = "Inversione a U a destra",
    [LANG_NL] = "U-bocht naar rechts",
    [LANG_JA] = "右にUターン",
    [LANG_KO] = "우측 유턴",
    [LANG_PL] = "Zawróć w prawo",
};

const char* str_092[NUM_LANGUAGES] = {
    [LANG_EN] = "Sharp right",
    [LANG_ZH] = "向右急轉",
    [LANG_DE] = "Scharf rechts",
    [LANG_FR] = "Serré à droite",
    [LANG_ES] = "Colócate a la derecha",
    [LANG_IT] = "Svolta a destra",
    [LANG_NL] = "Scherp rechts",
    [LANG_JA] = "右へ急カーブ",
    [LANG_KO] = "급 우회전",
    [LANG_PL] = "Skręć ostro w prawo",
};

const char* str_093[NUM_LANGUAGES] = {
    [LANG_EN] = "Turn right",
    [LANG_ZH] = "右轉",
    [LANG_DE] = "Rechts abbiegen",
    [LANG_FR] = "Tourner à droite",
    [LANG_ES] = "Media vuelta a la derecha",
    [LANG_IT] = "Gira a destra",
    [LANG_NL] = "Rechts afslaan",
    [LANG_JA] = "右折してください",
    [LANG_KO] = "우회전",
    [LANG_PL] = "Skręć w prawo",
};

const char* str_094[NUM_LANGUAGES] = {
    [LANG_EN] = "Keep right",
    [LANG_ZH] = "保持右側",
    [LANG_DE] = "Rechts halten",
    [LANG_FR] = "Gardez à droite",
    [LANG_ES] = "Sigue a la derecha",
    [LANG_IT] = "Mantieni la destra",
    [LANG_NL] = "Rechts aanhouden",
    [LANG_JA] = "右車線維持",
    [LANG_KO] = "오른쪽 유지",
    [LANG_PL] = "Zachować prawo",
};

const char* str_095[NUM_LANGUAGES] = {
    [LANG_EN] = "Ferry",
    [LANG_ZH] = "渡輪",
    [LANG_DE] = "Fähre",
    [LANG_FR] = "Ferry",
    [LANG_ES] = "Ferry",
    [LANG_IT] = "Traghetto",
    [LANG_NL] = "Veerboot",
    [LANG_JA] = "フェリー",
    [LANG_KO] = "페리",
    [LANG_PL] = "Prom",
};

const char* str_096[NUM_LANGUAGES] = {
    [LANG_EN] = "Ferry train",
    [LANG_ZH] = "火車渡輪",
    [LANG_DE] = "Autofähre",
    [LANG_FR] = "Train de marchandises",
    [LANG_ES] = "Tren de mercancías",
    [LANG_IT] = "Traghetto",
    [LANG_NL] = "Trein veerboot",
    [LANG_JA] = "フェリー電車",
    [LANG_KO] = "페리-열차",
    [LANG_PL] = "Prom",
};

const char* str_097[NUM_LANGUAGES] = {
    [LANG_EN] = "Roundabout left",
    [LANG_ZH] = "圓環繞行方向左",
    [LANG_DE] = "Kreisverkehr links",
    [LANG_FR] = "Rond-point à gauche",
    [LANG_ES] = "Rotonda a la izquierda",
    [LANG_IT] = "Rotatoria a sinistra",
    [LANG_NL] = "Rotonde links",
    [LANG_JA] = "左に迂回",
    [LANG_KO] = "왼쪽방향 회전교차로",
    [LANG_PL] = "Skręć w lewo na rondzie",
};

const char* str_098[NUM_LANGUAGES] = {
    [LANG_EN] = "Roundabout right",
    [LANG_ZH] = "圓環繞行方向右",
    [LANG_DE] = "Kreisverkehr rechts",
    [LANG_FR] = "Rond-point à droite",
    [LANG_ES] = "Rotonda a la derecha",
    [LANG_IT] = "Rotatoria a destra",
    [LANG_NL] = "Rotonde rechts",
    [LANG_JA] = "右に迂回",
    [LANG_KO] = "오른쪽 방향 회전교차로",
    [LANG_PL] = "Skręć w prawo na rondzie",
};

const char* str_099[NUM_LANGUAGES] = {
    [LANG_EN] = "Roundabout 1st exit",
    [LANG_ZH] = "圓環繞行",
    [LANG_DE] = "Kreisverkehr gegen UZS 1. Ausfahrt",
    [LANG_FR] = "Rond-point, première sortie",
    [LANG_ES] = "Rotonda, primera salida 1 de 1",
    [LANG_IT] = "1ª uscita rotatoria",
    [LANG_NL] = "1ste afslag rotonde",
    [LANG_JA] = "ラウンドアバウト1番出口",
    [LANG_KO] = "회전교차로 반시계 방향 1-1 출구",
    [LANG_PL] = "1. zjazd z ronda",
};

const char* str_100[NUM_LANGUAGES] = {
    [LANG_EN] = "Roundabout 1st exit",
    [LANG_ZH] = "圓環繞行",
    [LANG_DE] = "Kreisverkehr gegen UZS 1. Ausfahrt",
    [LANG_FR] = "Rond-point, première sortie",
    [LANG_ES] = "Rotonda, primera salida 1 de 2",
    [LANG_IT] = "1ª uscita rotatoria",
    [LANG_NL] = "1ste afslag rotonde",
    [LANG_JA] = "ラウンドアバウト1番出口",
    [LANG_KO] = "회전교차로 반시계 방향 1-2 출구",
    [LANG_PL] = "1. zjazd z ronda",
};

const char* str_101[NUM_LANGUAGES] = {
    [LANG_EN] = "Roundabout 1st exit",
    [LANG_ZH] = "圓環繞行",
    [LANG_DE] = "Kreisverkehr gegen UZS 1. Ausfahrt",
    [LANG_FR] = "Rond-point, première sortie",
    [LANG_ES] = "Rotonda, primera salida 1 de 3",
    [LANG_IT] = "1ª uscita rotatoria",
    [LANG_NL] = "1ste afslag rotonde",
    [LANG_JA] = "ラウンドアバウト1番出口",
    [LANG_KO] = "회전교차로 반시계 방향 1-3 출구",
    [LANG_PL] = "1. zjazd z ronda",
};

const char* str_102[NUM_LANGUAGES] = {
    [LANG_EN] = "Roundabout 2nd exit",
    [LANG_ZH] = "圓環繞行",
    [LANG_DE] = "Kreisverkehr gegen UZS 2. Ausfahrt",
    [LANG_FR] = "Rond-point, deuxième sortie",
    [LANG_ES] = "Rotonda segunda salida 2 de 2",
    [LANG_IT] = "2ª uscita rotatoria",
    [LANG_NL] = "2de afslag rotonde",
    [LANG_JA] = "ラウンドアバウト2番出口",
    [LANG_KO] = "회전교차로 반시계 방향 2-2 출구",
    [LANG_PL] = "2. zjazd z ronda",
};

const char* str_103[NUM_LANGUAGES] = {
    [LANG_EN] = "Roundabout 2nd exit",
    [LANG_ZH] = "圓環繞行",
    [LANG_DE] = "Kreisverkehr gegen UZS 2. Ausfahrt",
    [LANG_FR] = "Rond-point, deuxième sortie",
    [LANG_ES] = "Rotonda segunda salida 2 de 3",
    [LANG_IT] = "2ª uscita rotatoria",
    [LANG_NL] = "2de afslag rotonde",
    [LANG_JA] = "ラウンドアバウト2番出口",
    [LANG_KO] = "회전교차로 반시계 방향 2-3 출구",
    [LANG_PL] = "2. zjazd z ronda",
};

const char* str_104[NUM_LANGUAGES] = {
    [LANG_EN] = "Roundabout 3rd exit",
    [LANG_ZH] = "圓環繞行",
    [LANG_DE] = "Kreisverkehr gegen UZS 3. Ausfahrt",
    [LANG_FR] = "Rond-point, troisème sortie",
    [LANG_ES] = "Rotonda tercera salida 3 de 3",
    [LANG_IT] = "3ª uscita rotatoria",
    [LANG_NL] = "3de afslag rotonde",
    [LANG_JA] = "ラウンドアバウト3番出口",
    [LANG_KO] = "회전교차로 반시계 방향 3-3 출구",
    [LANG_PL] = "3. zjazd z ronda",
};

const char* str_105[NUM_LANGUAGES] = {
    [LANG_EN] = "Roundabout 1st exit",
    [LANG_ZH] = "圓環繞行",
    [LANG_DE] = "Kreisverkehr 1. Ausfahrt",
    [LANG_FR] = "Rond-point, première sortie",
    [LANG_ES] = "Rotonda, primera salida 1 de 1",
    [LANG_IT] = "1ª uscita rotatoria",
    [LANG_NL] = "1ste afslag rotonde",
    [LANG_JA] = "ラウンドアバウト1番出口",
    [LANG_KO] = "회전교차로 반시계 방향 1-1 출구",
    [LANG_PL] = "1. zjazd z ronda",
};

const char* str_106[NUM_LANGUAGES] = {
    [LANG_EN] = "Roundabout 1st exit",
    [LANG_ZH] = "圓環繞行",
    [LANG_DE] = "Kreisverkehr 1. Ausfahrt",
    [LANG_FR] = "Rond-point, première sortie",
    [LANG_ES] = "Rotonda, primera salida 1 de 2",
    [LANG_IT] = "1ª uscita rotatoria",
    [LANG_NL] = "1ste afslag rotonde",
    [LANG_JA] = "ラウンドアバウト1番出口",
    [LANG_KO] = "회전교차로 시계 방향 1-2 출구",
    [LANG_PL] = "1. zjazd z ronda",
};

const char* str_107[NUM_LANGUAGES] = {
    [LANG_EN] = "Roundabout 1st exit",
    [LANG_ZH] = "圓環繞行",
    [LANG_DE] = "Kreisverkehr 1. Ausfahrt",
    [LANG_FR] = "Rond-point, première sortie",
    [LANG_ES] = "Rotonda, primera salida 1 de 3",
    [LANG_IT] = "1ª uscita rotatoria",
    [LANG_NL] = "1ste afslag rotonde",
    [LANG_JA] = "ラウンドアバウト1番出口",
    [LANG_KO] = "회전교차로 시계 방향 1-3 출구",
    [LANG_PL] = "1. zjazd z ronda",
};

const char* str_108[NUM_LANGUAGES] = {
    [LANG_EN] = "Roundabout 2nd exit",
    [LANG_ZH] = "圓環繞行",
    [LANG_DE] = "Kreisverkehr 2. Ausfahrt",
    [LANG_FR] = "Rond-point, deuxième sortie",
    [LANG_ES] = "Rotonda segunda salida 2 de 2",
    [LANG_IT] = "2ª uscita rotatoria",
    [LANG_NL] = "2de afslag rotonde",
    [LANG_JA] = "ラウンドアバウト2番出口",
    [LANG_KO] = "회전교차로 시계 방향 2-2 출구",
    [LANG_PL] = "2. zjazd z ronda",
};

const char* str_109[NUM_LANGUAGES] = {
    [LANG_EN] = "Roundabout 2nd exit",
    [LANG_ZH] = "圓環繞行",
    [LANG_DE] = "Kreisverkehr 2. Ausfahrt",
    [LANG_FR] = "Rond-point, deuxième sortie",
    [LANG_ES] = "Rotonda segunda salida 2 de 3",
    [LANG_IT] = "2ª uscita rotatoria",
    [LANG_NL] = "2de afslag rotonde",
    [LANG_JA] = "ラウンドアバウト2番出口",
    [LANG_KO] = "회전교차로 시계 방향 2-3 출구",
    [LANG_PL] = "2. zjazd z ronda",
};

const char* str_110[NUM_LANGUAGES] = {
    [LANG_EN] = "Roundabout 3rd exit",
    [LANG_ZH] = "圓環繞行",
    [LANG_DE] = "Kreisverkehr 3. Ausfahrt",
    [LANG_FR] = "Rond-point, troisème sortie",
    [LANG_ES] = "Rotonda tercera salida 3 de 3",
    [LANG_IT] = "3ª uscita rotatoria",
    [LANG_NL] = "3de afslag rotonde",
    [LANG_JA] = "ラウンドアバウト3番出口",
    [LANG_KO] = "회전교차로 시계 방향 3-3 출구",
    [LANG_PL] = "3. zjazd z ronda",
};

const char* str_111[NUM_LANGUAGES] = {
    [LANG_EN] = "Roundabout fallback",
    [LANG_ZH] = "繞行圓環迴轉",
    [LANG_DE] = "Im Kreisverkehr drehen",
    [LANG_FR] = "Demi-tour au rond-point",
    [LANG_ES] = "Media vuelta en la rotonda",
    [LANG_IT] = "Ripresa rotatoria",
    [LANG_NL] = "U-turn op de rotonde",
    [LANG_JA] = "別の道へ迂回",
    [LANG_KO] = "회전교차로 직진",
    [LANG_PL] = "Zawróć na rondzie",
};

const char* str_112[NUM_LANGUAGES] = {
    [LANG_EN] = "Out of route",
    [LANG_ZH] = "偏離路線",
    [LANG_DE] = "Außerhalb der Strecke",
    [LANG_FR] = "Hors itinéraire",
    [LANG_ES] = "Fuera de ruta",
    [LANG_IT] = "Fuori percorso",
    [LANG_NL] = "Niet op de route",
    [LANG_JA] = "ルート外",
    [LANG_KO] = "경로 벗어남",
    [LANG_PL] = "Poza trasą",
};

const char* str_116[NUM_LANGUAGES] = {
    [LANG_EN] = "Settings",
    [LANG_ZH] = "設定",
    [LANG_DE] = "Einstellungen",
    [LANG_FR] = "Paramètres",
    [LANG_ES] = "Configuración",
    [LANG_IT] = "Impostazioni",
    [LANG_NL] = "Instellingen",
    [LANG_JA] = "設定",
    [LANG_KO] = "설정",
    [LANG_PL] = "Ustawienia",
};

const char* str_117[NUM_LANGUAGES] = {
    [LANG_EN] = "Riding",
    [LANG_ZH] = "騎乘",
    [LANG_DE] = "Fahren",
    [LANG_FR] = "Vélo",
    [LANG_ES] = "Ciclismo",
    [LANG_IT] = "Pedalata",
    [LANG_NL] = "Rijden",
    [LANG_JA] = "ライド",
    [LANG_KO] = "라이딩",
    [LANG_PL] = "Jazda",
};

const char* str_118[NUM_LANGUAGES] = {
    [LANG_EN] = "Screen layout",
    [LANG_ZH] = "螢幕佈局",
    [LANG_DE] = "Bildschirmaufbau",
    [LANG_FR] = "Mise en page de l'écran",
    [LANG_ES] = "Diseño de la pantalla",
    [LANG_IT] = "Layout dello schermo",
    [LANG_NL] = "Schermindeling",
    [LANG_JA] = "画面レイアウト",
    [LANG_KO] = "화면 레이아웃",
    [LANG_PL] = "Ekran danych",
};

const char* str_119[NUM_LANGUAGES] = {
    [LANG_EN] = "Accessories",
    [LANG_ZH] = "配件",
    [LANG_DE] = "Zubehör",
    [LANG_FR] = "Accessoires",
    [LANG_ES] = "Accesorios",
    [LANG_IT] = "Accessori",
    [LANG_NL] = "Accessoires",
    [LANG_JA] = "アクセサリー",
    [LANG_KO] = "액세서리",
    [LANG_PL] = "Akcesoria",
};

const char* str_120[NUM_LANGUAGES] = {
    [LANG_EN] = "System",
    [LANG_ZH] = "系統",
    [LANG_DE] = "System",
    [LANG_FR] = "Système",
    [LANG_ES] = "Sistema",
    [LANG_IT] = "Sistema",
    [LANG_NL] = "Systeem",
    [LANG_JA] = "システム",
    [LANG_KO] = "시스템",
    [LANG_PL] = "System",
};

const char* str_121[NUM_LANGUAGES] = {
    [LANG_EN] = "E-Bike details",
    [LANG_ZH] = "電動自行車詳情",
    [LANG_DE] = "E-Bike Details",
    [LANG_FR] = "Détails du vélo électrique",
    [LANG_ES] = "Detalles de la bicicleta eléctrica",
    [LANG_IT] = "Dettagli della bici elettrica",
    [LANG_NL] = "E-bike details",
    [LANG_JA] = "Eバイクの詳細",
    [LANG_KO] = "전기 자전거 세부 정보",
    [LANG_PL] = "Szczegóły roweru elektrycznego",
};

const char* str_122[NUM_LANGUAGES] = {
    [LANG_EN] = "Trip data",
    [LANG_ZH] = "騎乘數據",
    [LANG_DE] = "Fahrdaten",
    [LANG_FR] = "Données du trajet",
    [LANG_ES] = "Datos del viaje",
    [LANG_IT] = "Dati del viaggio",
    [LANG_NL] = "Reisgegevens",
    [LANG_JA] = "走行データ",
    [LANG_KO] = "여행 데이터",
    [LANG_PL] = "Podróż",
};

const char* str_123[NUM_LANGUAGES] = {
    [LANG_EN] = "Brightness",
    [LANG_ZH] = "亮度",
    [LANG_DE] = "Helligkeit",
    [LANG_FR] = "Luminosité",
    [LANG_ES] = "Retroiluminación de la pantalla",
    [LANG_IT] = "Luminosità",
    [LANG_NL] = "Helderheid",
    [LANG_JA] = "輝度",
    [LANG_KO] = "밝기",
    [LANG_PL] = "Jasność",
};

const char* str_124[NUM_LANGUAGES] = {
    [LANG_EN] = "E-Shift",
    [LANG_ZH] = "電子變速",
    [LANG_DE] = "E-Schaltung",
    [LANG_FR] = "Changement de vitesse électronique",
    [LANG_ES] = "Cambio electrónico",
    [LANG_IT] = "Cambio elettronico",
    [LANG_NL] = "Elektronische schakeling",
    [LANG_JA] = "Eシフト",
    [LANG_KO] = "전자 변속",
    [LANG_PL] = "Elektroniczna zmiana biegów",
};

const char* str_125[NUM_LANGUAGES] = {
    [LANG_EN] = "Radar",
    [LANG_ZH] = "雷達",
    [LANG_DE] = "Radar",
    [LANG_FR] = "Radar",
    [LANG_ES] = "Radar",
    [LANG_IT] = "Radar",
    [LANG_NL] = "Radar",
    [LANG_JA] = "レーダー",
    [LANG_KO] = "레이더",
    [LANG_PL] = "Radar",
};

const char* str_127[NUM_LANGUAGES] = {
    [LANG_EN] = "Trip distance",
    [LANG_ZH] = "騎乘距離",
    [LANG_DE] = "Fahrstrecke",
    [LANG_FR] = "Distance du trajet",
    [LANG_ES] = "Distancia de ruta",
    [LANG_IT] = "Distanza di guida",
    [LANG_NL] = "Rijafstand",
    [LANG_JA] = "走行距離",
    [LANG_KO] = "주행 거리",
    [LANG_PL] = "Dystans jazdy",
};

const char* str_128[NUM_LANGUAGES] = {
    [LANG_EN] = "Reset Trip distance",
    [LANG_ZH] = "重置騎乘距離",
    [LANG_DE] = "Fahrtstrecke zurücksetzen",
    [LANG_FR] = "Réinitialiser la distance du trajet",
    [LANG_ES] = "Restablecer la distancia de la ruta",
    [LANG_IT] = "Azzerare la distanza del viaggio",
    [LANG_NL] = "Ritafstand resetten",
    [LANG_JA] = "走行距離をリセットします",
    [LANG_KO] = "주행 거리를 초기화",
    [LANG_PL] = "Zresetuj dystans podróży",
};

const char* str_129[NUM_LANGUAGES] = {
    [LANG_EN] = "Do you want to reset the trip information? Press confirm to erase all trip data.",
    [LANG_ZH] = "您是否要重置行程資訊？按確認以清除所有行程資料。",
    [LANG_DE] = "Möchten Sie die Fahrdaten zurücksetzen? Drücken Sie Bestätigen, um alle Fahrdaten zu löschen.",
    [LANG_FR] = "Voulez-vous réinitialiser les informations du trajet? Appuyez sur confirmer pour effacer toutes les données du trajet.",
    [LANG_ES] = "¿Desea restablecer la información de la ruta? Presione confirmar para borrar todos los datos de la ruta.",
    [LANG_IT] = "Vuoi azzerare le informazioni del viaggio? Premi conferma per cancellare tutti i dati del viaggio.",
    [LANG_NL] = "Wilt u de reisgegevens resetten? Druk op bevestigen om alle reisgegevens te wissen.",
    [LANG_JA] = "走行情報をリセットしますか？確認を押すとすべてのデータが消去されます",
    [LANG_KO] = "여행 정보를 재설정하시겠습니까? 확인을 눌러 모든 여행 데이터를 지우세요.",
    [LANG_PL] = "Czy chcesz zresetować informacje o podróży? Naciśnij potwierdzenie, aby usunąć wszystkie dane podróży.",
};

const char* str_130[NUM_LANGUAGES] = {
    [LANG_EN] = "Yes",
    [LANG_ZH] = "是",
    [LANG_DE] = "Ja",
    [LANG_FR] = "Oui",
    [LANG_ES] = "Sí",
    [LANG_IT] = "Sì",
    [LANG_NL] = "Ja",
    [LANG_JA] = "はい",
    [LANG_KO] = "네",
    [LANG_PL] = "Tak",
};

const char* str_131[NUM_LANGUAGES] = {
    [LANG_EN] = "No",
    [LANG_ZH] = "否",
    [LANG_DE] = "Nein",
    [LANG_FR] = "Non",
    [LANG_ES] = "No",
    [LANG_IT] = "No",
    [LANG_NL] = "Nee",
    [LANG_JA] = "いいえ",
    [LANG_KO] = "아니요",
    [LANG_PL] = "Nie",
};

const char* str_134[NUM_LANGUAGES] = {
    [LANG_EN] = "Auto",
    [LANG_ZH] = "自動",
    [LANG_DE] = "Auto",
    [LANG_FR] = "Auto",
    [LANG_ES] = "Auto",
    [LANG_IT] = "Auto",
    [LANG_NL] = "Auto",
    [LANG_JA] = "自動",
    [LANG_KO] = "자동",
    [LANG_PL] = "Auto",
};

const char* str_135[NUM_LANGUAGES] = {
    [LANG_EN] = "Day mode",
    [LANG_ZH] = "白天模式",
    [LANG_DE] = "Tagesmodus",
    [LANG_FR] = "Mode jour",
    [LANG_ES] = "Modo día",
    [LANG_IT] = "Modalità giorno",
    [LANG_NL] = "Dagmodus",
    [LANG_JA] = "昼間モード",
    [LANG_KO] = "주간 모드",
    [LANG_PL] = "Tryb dzienny",
};

const char* str_136[NUM_LANGUAGES] = {
    [LANG_EN] = "Night mode",
    [LANG_ZH] = "夜間模式",
    [LANG_DE] = "Nachtmodus",
    [LANG_FR] = "Mode nuit",
    [LANG_ES] = "Modo noche",
    [LANG_IT] = "Modalità notte",
    [LANG_NL] = "Nachtmodus",
    [LANG_JA] = "夜間モード",
    [LANG_KO] = "야간 모드",
    [LANG_PL] = "Tryb nocny",
};

const char* str_138[NUM_LANGUAGES] = {
    [LANG_EN] = "Mode",
    [LANG_ZH] = "模式",
    [LANG_DE] = "Modus",
    [LANG_FR] = "Mode",
    [LANG_ES] = "Modo",
    [LANG_IT] = "Modalità",
    [LANG_NL] = "Modus",
    [LANG_JA] = "モード",
    [LANG_KO] = "모드",
    [LANG_PL] = "Tryb",
};

const char* str_141[NUM_LANGUAGES] = {
    [LANG_EN] = "Desired cadence",
    [LANG_ZH] = "目標踏頻",
    [LANG_DE] = "Gewünschte Trittfrequenz",
    [LANG_FR] = "Cadence souhaitée",
    [LANG_ES] = "Cadencia deseada",
    [LANG_IT] = "Cadenza desiderata",
    [LANG_NL] = "Gewenste trapfrequentie",
    [LANG_JA] = "目標ケイデンス",
    [LANG_KO] = "원하는 케이던스 설정",
    [LANG_PL] = "Pożądana kadencja",
};

const char* str_145[NUM_LANGUAGES] = {
    [LANG_EN] = "Alarm",
    [LANG_ZH] = "警報",
    [LANG_DE] = "Alarm",
    [LANG_FR] = "Alarme",
    [LANG_ES] = "Alarma",
    [LANG_IT] = "Allarme",
    [LANG_NL] = "Alarm",
    [LANG_JA] = "アラーム",
    [LANG_KO] = "알람",
    [LANG_PL] = "Alarm",
};

const char* str_146[NUM_LANGUAGES] = {
    [LANG_EN] = "Alarm beep",
    [LANG_ZH] = "警報聲",
    [LANG_DE] = "Alarmton",
    [LANG_FR] = "Bip d'alarme",
    [LANG_ES] = "Pitido de alarma",
    [LANG_IT] = "Suono di allarme",
    [LANG_NL] = "Alarmgeluid",
    [LANG_JA] = "アラーム音",
    [LANG_KO] = "알람 소리",
    [LANG_PL] = "Dźwięk alarmu",
};

const char* str_147[NUM_LANGUAGES] = {
    [LANG_EN] = "Add screen",
    [LANG_ZH] = "新增畫面",
    [LANG_DE] = "Bildschirm hinzufügen",
    [LANG_FR] = "Ajouter un écran",
    [LANG_ES] = "Agregar pantalla",
    [LANG_IT] = "Aggiungi schermo",
    [LANG_NL] = "Scherm toevoegen",
    [LANG_JA] = "画面を追加",
    [LANG_KO] = "화면 추가",
    [LANG_PL] = "Dodaj ekran",
};

const char* str_148[NUM_LANGUAGES] = {
    [LANG_EN] = "Screen ",
    [LANG_ZH] = "畫面",
    [LANG_DE] = "Bildschirm ",
    [LANG_FR] = "Écran ",
    [LANG_ES] = "Pantalla ",
    [LANG_IT] = "Schermata ",
    [LANG_NL] = "Scherm ",
    [LANG_JA] = "画面",
    [LANG_KO] = "화면 ",
    [LANG_PL] = "Ekran ",
};

 // 與str_249一樣,但str_158的"Restore default " 後面故意留一個" "是為了辨別不同選項  str_158 -> Screen layout  "Restore default " 使用
const char* str_158[NUM_LANGUAGES] = {
    [LANG_EN] = "Restore default ",
    [LANG_ZH] = "恢復預設",
    [LANG_DE] = "Standard wiederherstellen",
    [LANG_FR] = "Restaurer par défaut",
    [LANG_ES] = "Restaurar valor predeterminado",
    [LANG_IT] = "Ripristino predefinito",
    [LANG_NL] = "Standaard herstellen",
    [LANG_JA] = "デフォルトに戻す",
    [LANG_KO] = "기본값 복원",
    [LANG_PL] = "Przywróć wartości domyślne",
};


const char* str_172[NUM_LANGUAGES] = {
    [LANG_EN] = "Edit screen",
    [LANG_ZH] = "編輯畫面",
    [LANG_DE] = "Bildschirm bearbeiten",
    [LANG_FR] = "Modifier l'écran",
    [LANG_ES] = "Editar pantalla",
    [LANG_IT] = "Schermata di modifica",
    [LANG_NL] = "Scherm bewerken",
    [LANG_JA] = "画面を編集",
    [LANG_KO] = "편집 화면",
    [LANG_PL] = "Edytuj ekran",
};

const char* str_173[NUM_LANGUAGES] = {
    [LANG_EN] = "Display",
    [LANG_ZH] = "顯示",
    [LANG_DE] = "Anzeigen",
    [LANG_FR] = "Afficher",
    [LANG_ES] = "Pantalla",
    [LANG_IT] = "Mostra",
    [LANG_NL] = "Weergave",
    [LANG_JA] = "表示",
    [LANG_KO] = "표시",
    [LANG_PL] = "Pokaż",
};

const char* str_174[NUM_LANGUAGES] = {
    [LANG_EN] = "Style",
    [LANG_ZH] = "風格",
    [LANG_DE] = "Stil",
    [LANG_FR] = "Style",
    [LANG_ES] = "Estilo",
    [LANG_IT] = "Stile",
    [LANG_NL] = "Stijl",
    [LANG_JA] = "スタイル",
    [LANG_KO] = "스타일",
    [LANG_PL] = "Styl",
};

const char* str_175[NUM_LANGUAGES] = {
    [LANG_EN] = "%d field",
    [LANG_ZH] = "%d 欄位",
    [LANG_DE] = "%d Feld",
    [LANG_FR] = "%d champ",
    [LANG_ES] = "%d campo",
    [LANG_IT] = "%d campo",
    [LANG_NL] = "%d veld",

#ifdef _WIN32
    [LANG_JA] = "%d field", //"%dフィールド"
    [LANG_KO] = "%d field", //필드 %d개
#else
    [LANG_JA] = "%d 列",
    [LANG_KO] = "필드 %d개",
#endif

    [LANG_PL] = "%d pole",
};

//const char* str_176[NUM_LANGUAGES] = {
//    [LANG_EN] = "Field %d",
//    [LANG_ZH] = "欄位%d",
//    [LANG_DE] = "Feld %d",
//    [LANG_FR] = "Champ %d",
//    [LANG_ES] = "Campo %d",
//    [LANG_IT] = "Campo %d",
//    [LANG_NL] = "Veld %d",
//    [LANG_JA] = "フィールド%d",
//    [LANG_KO] = "필드 %d",
//    [LANG_PL] = "Pole %d",
//};

const char* str_176[NUM_LANGUAGES] = {
    [LANG_EN] = "Field ",
    [LANG_ZH] = "欄位",
    [LANG_DE] = "Feld ",
    [LANG_FR] = "Champ ",
    [LANG_ES] = "Campo ",
    [LANG_IT] = "Campo ",
    [LANG_NL] = "Veld ",
    [LANG_JA] = "列 ",
    [LANG_KO] = "필드 ",
    [LANG_PL] = "Pole ",
};

const char* str_177[NUM_LANGUAGES] = {
    [LANG_EN] = "Speed",
    [LANG_ZH] = "速度",
    [LANG_DE] = "Geschwindigkeit",
    [LANG_FR] = "Vitesse",
    [LANG_ES] = "Velocidad",
    [LANG_IT] = "Velocità",
    [LANG_NL] = "Snelheid",
    [LANG_JA] = "速度",
    [LANG_KO] = "속도",
    [LANG_PL] = "Prędkość",
};

const char* str_183[NUM_LANGUAGES] = {
    [LANG_EN] = "Range",
    [LANG_ZH] = "剩餘里程",
    [LANG_DE] = "Reichweite",
    [LANG_FR] = "Autonomie restante",
    [LANG_ES] = "Autonomía restante",
    [LANG_IT] = "Autonomia rimanente",
    [LANG_NL] = "Bereik",
    [LANG_JA] = "補助残距離",
    [LANG_KO] = "남은 주행 거리",
    [LANG_PL] = "Pozostały zasięg",
};

const char* str_189[NUM_LANGUAGES] = {
    [LANG_EN] = "Distance",
    [LANG_ZH] = "騎乘距離",
    [LANG_DE] = "Fahrstrecke",
    [LANG_FR] = "Distance",
    [LANG_ES] = "Distancia",
    [LANG_IT] = "Distanza",
    [LANG_NL] = "Afstand",
    [LANG_JA] = "走行距離",
    [LANG_KO] = "주행거리",
    [LANG_PL] = "Dystans",
};

const char* str_195[NUM_LANGUAGES] = {
    [LANG_EN] = "Trip time",
    [LANG_ZH] = "行程時間",
    [LANG_DE] = "Fahrzeit",
    [LANG_FR] = "Temps de trajet",
    [LANG_ES] = "Tiempo de viaje",
    [LANG_IT] = "Tempo di viaggio",
    [LANG_NL] = "Reistijd",
    [LANG_JA] = "走行時間",
    [LANG_KO] = "주행 시간",
    [LANG_PL] = "Czas podróży",
};

const char* str_201[NUM_LANGUAGES] = {
    [LANG_EN] = "Cadence",
    [LANG_ZH] = "踏頻",
    [LANG_DE] = "Trittfrequenz",
    [LANG_FR] = "Cadence",
    [LANG_ES] = "Cadencia",
    [LANG_IT] = "Cadenza",
    [LANG_NL] = "Cadans",
    [LANG_JA] = "ケイデンス",
    [LANG_KO] = "케이던스",
    [LANG_PL] = "Kadencja",
};

// str_031 與 str_207 英文相同 Slf頁面 選單內 字首大寫 使用 "ODO" 不空一個 " " 索引
const char* str_207[NUM_LANGUAGES] = {
    [LANG_EN] = "ODO",
    [LANG_ZH] = "總里程",
    [LANG_DE] = "Gesamtstrecke",
    [LANG_FR] = "Odomètre",
    [LANG_ES] = "Odómetro",
    [LANG_IT] = "Odometro",
    [LANG_NL] = "Odometer",
    [LANG_JA] = "総走行距離",
    [LANG_KO] = "오도미터",
    [LANG_PL] = "Licznik kilometrów",
};

const char* str_209[NUM_LANGUAGES] = {
    [LANG_EN] = "Are you sure you want to reset to the default data screen?",
    [LANG_ZH] = "您確定要重設為預設畫面嗎?",
    [LANG_DE] = "Sind Sie sicher, dass Sie die Datenbildschirme zurücksetzen möchten?",
    [LANG_FR] = "Êtes-vous sûr de vouloir réinitialiser l'écran de données par défaut ?",
    [LANG_ES] = "¿Está seguro de que desea restablecer la pantalla de datos predeterminada?",
    [LANG_IT] = "Sei sicuro di voler ripristinare lo schermo dei dati predefinito?",
    [LANG_NL] = "Weet u zeker dat u het standaardgegevensscherm wilt resetten?",
    [LANG_JA] = "デフォルト画面にリセットしますか？",
    [LANG_KO] = "기본 데이터 화면으로 재설정하시겠습니까?",
    [LANG_PL] = "Czy na pewno chcesz zresetować do domyślnego ekranu danych?",
};

const char* str_214[NUM_LANGUAGES] = {
    [LANG_EN] = "Add accessories",
    [LANG_ZH] = "添加配件",
    [LANG_DE] = "Zubehör hinzufügen",
    [LANG_FR] = "Ajouter des accessoires",
    [LANG_ES] = "Agregar accesorios",
    [LANG_IT] = "Aggiungi accessori",
    [LANG_NL] = "Accessoires toevoegen",
    [LANG_JA] = "アクセサリを追加",
    [LANG_KO] = "액세서리 추가",
    [LANG_PL] = "Dodaj akcesoria",
};

const char* str_215[NUM_LANGUAGES] = {
    [LANG_EN] = "Heart rate",
    [LANG_ZH] = "心率",
    [LANG_DE] = "Herzfrequenz",
    [LANG_FR] = "Fréquence cardiaque",
    [LANG_ES] = "Frecuencia cardíaca",
    [LANG_IT] = "Frequenza cardiaca",
    [LANG_NL] = "Hartslag",
    [LANG_JA] = "心拍数",
    [LANG_KO] = "심박수",
    [LANG_PL] = "Tętno",
};

const char* str_216[NUM_LANGUAGES] = {
    [LANG_EN] = "Connected",
    [LANG_ZH] = "已連線",
    [LANG_DE] = "Verbunden",
    [LANG_FR] = "Connecté",
    [LANG_ES] = "Conectado",
    [LANG_IT] = "Collegato",
    [LANG_NL] = "Verbonden",
    [LANG_JA] = "接続済み",
    [LANG_KO] = "연결됨",
    [LANG_PL] = "Połączony",
};

const char* str_217[NUM_LANGUAGES] = {
    [LANG_EN] = "Power meter",
    [LANG_ZH] = "功率計",
    [LANG_DE] = "Leistungsmesser",
    [LANG_FR] = "Capteur de puissance",
    [LANG_ES] = "Medidor de potencia",
    [LANG_IT] = "Misuratore di potenza",
    [LANG_NL] = "Vermogensmeter",
    [LANG_JA] = "パワーメーター",
    [LANG_KO] = "파워미터",
    [LANG_PL] = "Miernik mocy",
};

const char* str_219[NUM_LANGUAGES] = {
    [LANG_EN] = "Front Aegis Tire Checker",
    [LANG_ZH] = "前 Aegis Tire Checker",
    [LANG_DE] = "Aegis Tire Checker Vorne",
    [LANG_FR] = "Aegis capteur de pression avant",
    [LANG_ES] = "Aegis Tire Checker delantero",
    [LANG_IT] = "Aegis Tire Checker anteriore",
    [LANG_NL] = "Voor Aegis Tire Checker",
    [LANG_JA] = "フロント Aegis タイヤチェッカー",
    [LANG_KO] = "전면 Aegis Tire Checker",
    [LANG_PL] = "Przód Aegis Tire Checker",
};

const char* str_220[NUM_LANGUAGES] = {
    [LANG_EN] = "Rear Aegis Tire Checker",
    [LANG_ZH] = "後 Aegis Tire Checker",
    [LANG_DE] = "Aegis Tire Checker Hinten",
    [LANG_FR] = "Aegis capteur de pression arrière",
    [LANG_ES] = "Aegis Tire Checker trasero",
    [LANG_IT] = "Aegis Tire Checker posteriore",
    [LANG_NL] = "Achter Aegis Tire Checker",
    [LANG_JA] = "リア Aegis タイヤチェッカー",
    [LANG_KO] = "후면 Aegis Tire Checker",
    [LANG_PL] = "Tył Aegis Tire Checker",
};

const char* str_223[NUM_LANGUAGES] = {
    [LANG_EN] = "Select your accessory",
    [LANG_ZH] = "選擇您的配件",
    [LANG_DE] = "Wählen Sie Ihr Zubehör aus",
    [LANG_FR] = "Sélectionnez votre accessoire",
    [LANG_ES] = "Seleccione su accesorio",
    [LANG_IT] = "Seleziona il tuo accessorio",
    [LANG_NL] = "Selecteer uw accessoire",
    [LANG_JA] = "アクセサリーを選択してください",
    [LANG_KO] = "액세서리를 선택하세요",
    [LANG_PL] = "Wybierz swoje akcesorium",
};

const char* str_229[NUM_LANGUAGES] = {
    [LANG_EN] = "Please identify the wireless protocol",
    [LANG_ZH] = "請選擇無線協議",
    [LANG_DE] = "Bitte wählen Sie das Drahtlos-Protokoll",
    [LANG_FR] = "Veuillez identifier le protocole sans fil",
    [LANG_ES] = "Por favor, identifique el protocolo inalámbrico",
    [LANG_IT] = "Si prega di identificare il protocollo wireless",
    [LANG_NL] = "Geef alstublieft het draadloze protocol aan",
    [LANG_JA] = "ワイヤレスプロトコルを選択してください",
    [LANG_KO] = "무선 프로토콜을 식별하십시오",
    [LANG_PL] = "Proszę zidentyfikować protokół bezprzewodowy",
};

const char* str_233[NUM_LANGUAGES] = {
    [LANG_EN] = "Turn-on your accessory to activate the connection.",
    [LANG_ZH] = "開啟您的配件以啟動連接",
    [LANG_DE] = "Schalten Sie Ihr Zubehör ein, um die Verbindung zu aktivieren",
    [LANG_FR] = "Allumez votre accessoire pour activer la connexion",
    [LANG_ES] = "Encienda su accesorio para activar la conexión",
    [LANG_IT] = "Accendi il tuo accessorio per attivare la connessione",
    [LANG_NL] = "Schakel uw accessoire in om de verbinding te activeren",
    [LANG_JA] = "アクセサリーの電源を入れて接続してください",
    [LANG_KO] = "액세서리를 켜서 연결을 활성화하세요",
    [LANG_PL] = "Włącz akcesorium, aby aktywować połączenie",
};

const char* str_234[NUM_LANGUAGES] = {
    [LANG_EN] = "Scanning...",
    [LANG_ZH] = "正在搜尋...",
    [LANG_DE] = "Scannen...",
    [LANG_FR] = "Balayage...",
    [LANG_ES] = "Buscando...",
    [LANG_IT] = "Scansione...",
    [LANG_NL] = "Scannen...",
    [LANG_JA] = "検索中...",
    [LANG_KO] = "스캐닝...",
    [LANG_PL] = "Skanowanie...",
};

const char* str_235[NUM_LANGUAGES] = {
    [LANG_EN] = "Accessory not found",
    [LANG_ZH] = "未找到配件",
    [LANG_DE] = "Zubehör nicht gefunden",
    [LANG_FR] = "Accessoire non trouvé",
    [LANG_ES] = "Accesorio no encontrado",
    [LANG_IT] = "Accessorio non trovato",
    [LANG_NL] = "Accessoire niet gevonden",
    [LANG_JA] = "アクセサリーが見つかりません",
    [LANG_KO] = "액세서리를 찾을 수 없습니다",
    [LANG_PL] = "Akcesorium nie znaleziono",
};

const char* str_246[NUM_LANGUAGES] = {
    [LANG_EN] = "Date & Time",
    [LANG_ZH] = "日期與時間",
    [LANG_DE] = "Datum & Uhrzeit",
    [LANG_FR] = "Date et heure",
    [LANG_ES] = "Fecha y hora",
    [LANG_IT] = "Data e ora",
    [LANG_NL] = "Datum en tijd",
    [LANG_JA] = "日付と時刻",
    [LANG_KO] = "날짜 및 시간",
    [LANG_PL] = "Data i godzina",
};

const char* str_247[NUM_LANGUAGES] = {
    [LANG_EN] = "Unit",
    [LANG_ZH] = "單位",
    [LANG_DE] = "Einheit",
    [LANG_FR] = "Unité",
    [LANG_ES] = "Unidad",
    [LANG_IT] = "Unità",
    [LANG_NL] = "Eenheid",
    [LANG_JA] = "単位",
    [LANG_KO] = "단위",
    [LANG_PL] = "Jednostka",
};

// 與str_158 一樣,但str_249 的"Restore default" 沒有留一個" "是為了辨別不同選項  str_249 -> System >> "Restore default" 使用
const char* str_249[NUM_LANGUAGES] = {
    [LANG_EN] = "Restore default",
    [LANG_ZH] = "恢復預設",
    [LANG_DE] = "Werkseinstellungen wiederherstellen",
    [LANG_FR] = "Restaurer les paramètres par défaut",
    [LANG_ES] = "Restaurar los valores predeterminados",
    [LANG_IT] = "Ripristina impostazioni predefinite",
    [LANG_NL] = "Herstel standaardinstellingen",
    [LANG_JA] = "デフォルトに戻す",
    [LANG_KO] = "기본값 복원",
    [LANG_PL] = "Przywróć ustawienia domyślne",
};

const char* str_265[NUM_LANGUAGES] = {
    [LANG_EN] = "Date",
    [LANG_ZH] = "日期",
    [LANG_DE] = "Datum",
    [LANG_FR] = "Date",
    [LANG_ES] = "Fecha",
    [LANG_IT] = "Data",
    [LANG_NL] = "Datum",
    [LANG_JA] = "日付",
    [LANG_KO] = "날짜",
    [LANG_PL] = "Data",
};

const char* str_270[NUM_LANGUAGES] = {
    [LANG_EN] = "Are you sure you want to restore this device to default?",
    [LANG_ZH] = "您確定要將此設備恢復為預設值嗎？",
    [LANG_DE] = "Möchten Sie dieses Gerät wirklich auf die Werkseinstellungen zurücksetzen?",
    [LANG_FR] = "Êtes-vous sûr de vouloir restaurer cet appareil aux paramètres par défaut",
    [LANG_ES] = "¿Está seguro de que desea restaurar este dispositivo a los valores predeterminados?",
    [LANG_IT] = "Sei sicuro di voler ripristinare questo dispositivo alle impostazioni predefinite?",
    [LANG_NL] = "Weet u zeker dat u dit apparaat wilt herstellen naar de fabrieksinstellingen?",
    [LANG_JA] = "このデバイスを初期設定に戻しますか？",
    [LANG_KO] = "이 장치를 기본 설정으로 복원하시겠습니까",
    [LANG_PL] = "Czy na pewno chcesz przywrócić to urządzenie do ustawień domyślnych?",
};

const char* str_274[NUM_LANGUAGES] = {
    [LANG_EN] = "Bike details",
    [LANG_ZH] = "自行車詳情",
    [LANG_DE] = "Fahrrad-Details",
    [LANG_FR] = "Détails du vélo",
    [LANG_ES] = "Detalles de la bicicleta",
    [LANG_IT] = "Dettagli della bici",
    [LANG_NL] = "Systeem details",
    [LANG_JA] = "自転車の詳細",
    [LANG_KO] = "자전거 세부정보",
    [LANG_PL] = "Szczegóły roweru",
};

const char* str_275[NUM_LANGUAGES] = {
    [LANG_EN] = "E-Parts",
    [LANG_ZH] = "電子零件",
    [LANG_DE] = "E-Teile",
    [LANG_FR] = "Pièces électroniques",
    [LANG_ES] = "E-Parts",
    [LANG_IT] = "Parti elettroniche",
    [LANG_NL] = "Elektronische onderdelen",
    [LANG_JA] = "電子部品",
    [LANG_KO] = "전자 부품",
    [LANG_PL] = "Części elektroniczne",
};

const char* str_276[NUM_LANGUAGES] = {
    [LANG_EN] = "Frame number",
    [LANG_ZH] = "車架號碼",
    [LANG_DE] = "Rahmennummer",
    [LANG_FR] = "Numéro de cadre",
    [LANG_ES] = "Número de cuadro",
    [LANG_IT] = "Numero di telaio",
    [LANG_NL] = "Framenummer",
    [LANG_JA] = "フレーム番号",
    [LANG_KO] = "프레임 번호",
    [LANG_PL] = "Numer ramy",
};

const char* str_286[NUM_LANGUAGES] = {
    [LANG_EN] = "Firmware version",
    [LANG_ZH] = "韌體版本",
    [LANG_DE] = "Firmware Version",
    [LANG_FR] = "Version du firmware",
    [LANG_ES] = "Versión de firmware",
    [LANG_IT] = "Versione del firmware",
    [LANG_NL] = "Firmwareversie",
    [LANG_JA] = "ファームウェアバージョン",
    [LANG_KO] = "펌웨어 버전",
    [LANG_PL] = "Wersja firmware",
};

const char* str_287[NUM_LANGUAGES] = {
    [LANG_EN] = "Product serial number",
    [LANG_ZH] = "產品序號",
    [LANG_DE] = "Produkt-Seriennummer",
    [LANG_FR] = "Numéro de série du produit",
    [LANG_ES] = "Número de serie del producto",
    [LANG_IT] = "Numero di serie del prodotto",
    [LANG_NL] = "Serienummer van het product",
    [LANG_JA] = "製品シリアル番号",
    [LANG_KO] = "제품 일련번호",
    [LANG_PL] = "Numer seryjny produktu",
};

const char* str_304[NUM_LANGUAGES] = {
    [LANG_EN] = "Please select the day mode backlight brightness.",
    [LANG_ZH] = "請選擇日間模式背光的亮度",
    [LANG_DE] = "Bitte wählen Sie die Helligkeit für die Hintergrundbeleuchtung im Tagesmodus",
    [LANG_FR] = "Veuillez sélectionner la luminosité pour le rétroéclairage du mode jour",
    [LANG_ES] = "Seleccione el brillo para la retroiluminación del modo diurno",
    [LANG_IT] = "Seleziona la luminosità per la retroilluminazione della modalità giorno",
    [LANG_NL] = "Selecteer de helderheid voor de achtergrondverlichting in de dagmodus",
    [LANG_JA] = "昼間モードのバックライト輝度を選択してください",
    [LANG_KO] = "주간 모드 백라이트의 밝기를 선택하세요",
    [LANG_PL] = "Wybierz jasność dla podświetlenia trybu dziennego",
};

const char* str_305[NUM_LANGUAGES] = {
    [LANG_EN] = "Please select the night mode backlight brightness.",
    [LANG_ZH] = "請選擇夜間模式的背光亮度",
    [LANG_DE] = "Bitte wählen Sie die Helligkeit für die Hintergrundbeleuchtung im Nachtmodus",
    [LANG_FR] = "Veuillez sélectionner la luminosité pour le rétroéclairage du mode nuit",
    [LANG_ES] = "Seleccione el brillo para la retroiluminación del modo nocturno",
    [LANG_IT] = "Seleziona la luminosità per la retroilluminazione della modalità notte",
    [LANG_NL] = "Selecteer de helderheid voor de achtergrondverlichting in de nachtmodus",
    [LANG_JA] = "夜間モードのバックライト輝度を選択してください",
    [LANG_KO] = "야간 모드 백라이트의 밝기를 선택하세요",
    [LANG_PL] = "Wybierz jasność dla podświetlenia trybu nocnego",
};

const char* str_306[NUM_LANGUAGES] = {
    [LANG_EN] = "Fixed backlight",
    [LANG_ZH] = "固定背光",
    [LANG_DE] = "Feste Hintergrundbeleuchtung",
    [LANG_FR] = "Rétroéclairage fixe",
    [LANG_ES] = "Retroiluminación fija",
    [LANG_IT] = "Retroilluminazione fissa",
    [LANG_NL] = "Vaste achtergrondverlichting",
    [LANG_JA] = "固定バックライト",
    [LANG_KO] = "고정 백라이트",
    [LANG_PL] = "Stałe podświetlenie",
};

const char* str_307[NUM_LANGUAGES] = {
    [LANG_EN] = "Please select the desired Fixed backlight brightness",
    [LANG_ZH] = "請選擇固定背光亮度",
    [LANG_DE] = "Bitte wählen Sie die gewünschte Helligkeit der festen Hintergrundbeleuchtung",
    [LANG_FR] = "Veuillez sélectionner la luminosité du rétroéclairage fixe souhaitée",
    [LANG_ES] = "Seleccione el brillo de la retroiluminación fija que desee",
    [LANG_IT] = "Selezionare la luminosità desiderata della retroilluminazione fissa",
    [LANG_NL] = "Selecteer de gewenste helderheid van de vaste achtergrondverlichting",
    [LANG_JA] = "希望する固定バックライトの明るさを選択してください",
    [LANG_KO] = "원하는 고정 백라이트 밝기를 선택하십시오.",
    [LANG_PL] = "Wybierz żądaną jasność stałego podświetlenia",
};

const char* str_309[NUM_LANGUAGES] = {
    [LANG_EN] = "Protocol",
    [LANG_ZH] = "協定",
    [LANG_DE] = "Protokoll",
    [LANG_FR] = "Protocole",
    [LANG_ES] = "Protocolo",
    [LANG_IT] = "Protocollo",
    [LANG_NL] = "Protocol",
    [LANG_JA] = "プロトコル",
    [LANG_KO] = "프로토콜",
    [LANG_PL] = "Protokół",
};

const char* str_310[NUM_LANGUAGES] = {
    [LANG_EN] = "Forget this device",
    [LANG_ZH] = "移除此裝置",
    [LANG_DE] = "Dieses Gerät entfernen",
    [LANG_FR] = "Supprimer cet appareil",
    [LANG_ES] = "Eliminar este dispositivo",
    [LANG_IT] = "Rimuovi questo dispositivo",
    [LANG_NL] = "Dit apparaat verwijderen",
    [LANG_JA] = "このデバイスを削除します",
    [LANG_KO] = "이 장치를 삭제하다",
    [LANG_PL] = "Usuń to urządzenie",
};

const char* str_311[NUM_LANGUAGES] = {
    [LANG_EN] = "Are you sure you want to remove this device?",
    [LANG_ZH] = "確定要移除此裝置?",
    [LANG_DE] = "Sind Sie sicher, dass Sie dieses Gerät entfernen möchten?",
    [LANG_FR] = "Êtes-vous sûr de vouloir supprimer cet appareil ?",
    [LANG_ES] = "¿Está seguro de que desea eliminar este dispositivo?",
    [LANG_IT] = "Sei sicuro di voler rimuovere questo dispositivo?",
    [LANG_NL] = "Weet u zeker dat u dit apparaat wilt verwijderen?",
    [LANG_JA] = "このデバイスを削除してもよろしいですか？",
    [LANG_KO] = "이 장치를 제거하시겠습니까?",
    [LANG_PL] = "Czy na pewno chcesz usunąć to urządzenie?",
};

const char* str_312[NUM_LANGUAGES] = {
    [LANG_EN] = "Time",
    [LANG_ZH] = "時間",
    [LANG_DE] = "Uhrzeit",
    [LANG_FR] = "Heure",
    [LANG_ES] = "Hora",
    [LANG_IT] = "Ora",
    [LANG_NL] = "Tijd",
    [LANG_JA] = "時刻",
    [LANG_KO] = "시간",
    [LANG_PL] = "Czas",
};

const char* str_313[NUM_LANGUAGES] = {
    [LANG_EN] = "Calories",
    [LANG_ZH] = "卡路里",
    [LANG_DE] = "Kalorien",
    [LANG_FR] = "Calories",
    [LANG_ES] = "Calorías",
    [LANG_IT] = "Calorie",
    [LANG_NL] = "Calorieën",
    [LANG_JA] = "カロリー",
    [LANG_KO] = "칼로리",
    [LANG_PL] = "Kalorie",
};

const char* str_314[NUM_LANGUAGES] = {
    [LANG_EN] = "Elevation",
    [LANG_ZH] = "海拔",
    [LANG_DE] = "Höhenmeter",
    [LANG_FR] = "Altitude",
    [LANG_ES] = "Altitud",
    [LANG_IT] = "Altitudine",
    [LANG_NL] = "Hoogte",
    [LANG_JA] = "標高",
    [LANG_KO] = "고도",
    [LANG_PL] = "Wysokość",
};

const char* str_315[NUM_LANGUAGES] = {
    [LANG_EN] = "Phone battery",
    [LANG_ZH] = "手機電量",
    [LANG_DE] = "Telefon Akku",
    [LANG_FR] = "Batterie de téléphone",
    [LANG_ES] = "Batería del teléfono",
    [LANG_IT] = "Batteria telefono",
    [LANG_NL] = "Telefoon batterij",
    [LANG_JA] = "スマートフォンのバッテリー残量",
    [LANG_KO] = "전화 배터리",
    [LANG_PL] = "Akumulator telefonu",
};

const char* str_316[NUM_LANGUAGES] = {
    [LANG_EN] = "Avg speed",
    [LANG_ZH] = "平均速度",
    [LANG_DE] = "Ø Geschwindigkeit",
    [LANG_FR] = "Vitesse moyenne",
    [LANG_ES] = "Velocidad media",
    [LANG_IT] = "Velocità media",
    [LANG_NL] = "Gem. snelheid",
    [LANG_JA] = "平均速度",
    [LANG_KO] = "평균속도",
    [LANG_PL] = "Śr. prędkość",
};

const char* str_317[NUM_LANGUAGES] = {
    [LANG_EN] = "Avg cadence",
    [LANG_ZH] = "平均踏頻",
    [LANG_DE] = "Ø Trittfrequenz",
    [LANG_FR] = "Cadence moyenne",
    [LANG_ES] = "Cadencia media",
    [LANG_IT] = "Cadenza media",
    [LANG_NL] = "Gem. cadans",
    [LANG_JA] = "平均ケイデンス",
    [LANG_KO] = "평균 케이던스",
    [LANG_PL] = "Śr. kadencja",
};

const char* str_318[NUM_LANGUAGES] = {
    [LANG_EN] = "Power",
    [LANG_ZH] = "功率",
    [LANG_DE] = "Leistung",
    [LANG_FR] = "Puissance",
    [LANG_ES] = "Potencia",
    [LANG_IT] = "Potenza",
    [LANG_NL] = "Vermogen",
    [LANG_JA] = "パワー",
    [LANG_KO] = "출력",
    [LANG_PL] = "Moc",
};

const char* str_319[NUM_LANGUAGES] = {
    [LANG_EN] = "Avg power",
    [LANG_ZH] = "平均功率",
    [LANG_DE] = "Ø Leistung",
    [LANG_FR] = "Puissance moyenne",
    [LANG_ES] = "Potencia media",
    [LANG_IT] = "Potenza media",
    [LANG_NL] = "Gem vermogen",
    [LANG_JA] = "平均パワー",
    [LANG_KO] = "평균 출력",
    [LANG_PL] = "Śr. moc",
};

const char* str_320[NUM_LANGUAGES] = {
    [LANG_EN] = "Battery level",
    [LANG_ZH] = "電池電量",
    [LANG_DE] = "Akkustand",
    [LANG_FR] = "Niveau de la batterie",
    [LANG_ES] = "Nivel de batería",
    [LANG_IT] = "Livello batteria",
    [LANG_NL] = "Batterijniveau",
    [LANG_JA] = "バッテリー残量",
    [LANG_KO] = "배터리 레벨",
    [LANG_PL] = "Poziom naładowania akumulatora",
};

const char* str_321[NUM_LANGUAGES] = {
    [LANG_EN] = "Main battery",
    [LANG_ZH] = "主電池",
    [LANG_DE] = "Hauptakku",
    [LANG_FR] = "Batterie principale",
    [LANG_ES] = "Batería principal",
    [LANG_IT] = "Batteria principale",
    [LANG_NL] = "Primaire batterij",
    [LANG_JA] = "メインバッテリー",
    [LANG_KO] = "메인 배터리",
    [LANG_PL] = "akumulator główny",
};

const char* str_322[NUM_LANGUAGES] = {
    [LANG_EN] = "Sub battery",
    [LANG_ZH] = "副電池",
    [LANG_DE] = "Zusatzakku",
    [LANG_FR] = "Extension de batterie",
    [LANG_ES] = "Batería extra",
    [LANG_IT] = "Batteria supplementare",
    [LANG_NL] = "Uitbreiding batterij",
    [LANG_JA] = "サブバッテリー",
    [LANG_KO] = "보조 배터리",
    [LANG_PL] = "akumulator dodatkowy",
};

const char* str_323[NUM_LANGUAGES] = {
    [LANG_EN] = "Heart rate",
    [LANG_ZH] = "心率",
    [LANG_DE] = "Herzfrequenz",
    [LANG_FR] = "Fréquence cardiaque",
    [LANG_ES] = "Frecuencia cardíaca",
    [LANG_IT] = "Frequenza cardiaca",
    [LANG_NL] = "Hartslag",
    [LANG_JA] = "心拍数",
    [LANG_KO] = "심박수",
    [LANG_PL] = "Tętno",
};

const char* str_324[NUM_LANGUAGES] = {
    [LANG_EN] = "Max speed",
    [LANG_ZH] = "最大速度",
    [LANG_DE] = "Max. Geschwindigkeit",
    [LANG_FR] = "Vitesse max",
    [LANG_ES] = "Velocidad máxima",
    [LANG_IT] = "Velocità massima",
    [LANG_NL] = "Max. snelheid",
    [LANG_JA] = "最高速度",
    [LANG_KO] = "최고속도",
    [LANG_PL] = "Maks. prędkość",
};

const char* str_325[NUM_LANGUAGES] = {
    [LANG_EN] = "Max power",
    [LANG_ZH] = "最大功率",
    [LANG_DE] = "Max. Leistung",
    [LANG_FR] = "Puissance max",
    [LANG_ES] = "Potencia máxima",
    [LANG_IT] = "Potenza massima",
    [LANG_NL] = "Max vermogen",
    [LANG_JA] = "最大パワー",
    [LANG_KO] = "최대 파워",
    [LANG_PL] = "Maks. moc",
};

const char* str_326[NUM_LANGUAGES] = {
    [LANG_EN] = "Max cadence",
    [LANG_ZH] = "最大踏頻",
    [LANG_DE] = "Max. Trittfrequenz",
    [LANG_FR] = "Cadence max",
    [LANG_ES] = "Cadencia máxima",
    [LANG_IT] = "Cadenza massima",
    [LANG_NL] = "Max cadans",
    [LANG_JA] = "最大ケイデンス",
    [LANG_KO] = "최대 케이던스",
    [LANG_PL] = "Maks. kadencja",
};

const char* str_327[NUM_LANGUAGES] = {
    [LANG_EN] = "Front Tire",
    [LANG_ZH] = "前胎壓",
    [LANG_DE] = "Vorderreifen",
    [LANG_FR] = "Pneu Avant",
    [LANG_ES] = "Neumático Delantero",
    [LANG_IT] = "Pneumatico Anteriore",
    [LANG_NL] = "Voorband",
    [LANG_JA] = "フロントタイヤ空気圧",
    [LANG_KO] = "앞타이어",
    [LANG_PL] = "Opona Przednia",
};

const char* str_328[NUM_LANGUAGES] = {
    [LANG_EN] = "Rear Tire",
    [LANG_ZH] = "後胎壓",
    [LANG_DE] = "Hinterreifen",
    [LANG_FR] = "Pneu Arrière",
    [LANG_ES] = "Neumático Trasero",
    [LANG_IT] = "Pneumatico Posteriore",
    [LANG_NL] = "Achterband",
    [LANG_JA] = "リアタイヤ空気圧",
    [LANG_KO] = "뒷타이어",
    [LANG_PL] = "Opona Tylna",
};

const char* str_329[NUM_LANGUAGES] = {
    [LANG_EN] = "English",
    [LANG_ZH] = "繁體中文",
    [LANG_DE] = "Deutsch",
    [LANG_FR] = "Français",
    [LANG_ES] = "Español",
    [LANG_IT] = "Italiano",
    [LANG_NL] = "Nederlands",
    [LANG_JA] = "日本語",
    [LANG_KO] = "한국어",
    [LANG_PL] = "Polski",
};

const char* str_332[NUM_LANGUAGES] = {
    [LANG_EN] = "Disconnected",
    [LANG_ZH] = "斷線",
    [LANG_DE] = "Getrennt",
    [LANG_FR] = "Déconnecté",
    [LANG_ES] = "Desconectado",
    [LANG_IT] = "Disconnesso",
    [LANG_NL] = "Verbroken",
    [LANG_JA] = "接続が切れました",
    [LANG_KO] = "연결 끊김",
    [LANG_PL] = "Rozłączono",
};

const char* str_333[NUM_LANGUAGES] = {
    [LANG_EN] = "Unpaired",
    [LANG_ZH] = "未配對",
    [LANG_DE] = "Nicht gekoppelt",
    [LANG_FR] = "Non appairé",
    [LANG_ES] = "No emparejado",
    [LANG_IT] = "Non associato",
    [LANG_NL] = "Niet gekoppeld",
    [LANG_JA] = "ペアリングされていません",
    [LANG_KO] = "페어링 안 됨",
    [LANG_PL] = "Nie sparowano",
};

const char* str_335[NUM_LANGUAGES] = {
    [LANG_EN] = "Tire pressure upper limit",
    [LANG_ZH] = "胎壓上限",
    [LANG_DE] = "Reifendruck Obergrenze",
    [LANG_FR] = "Limite supérieure de pression des pneus",
    [LANG_ES] = "Límite superior de presión de los neumáticos",
    [LANG_IT] = "Limite superiore della pressione dei pneumatici",
    [LANG_NL] = "Bovenlimiet van de bandenspanning",
    [LANG_JA] = "タイヤ空気圧上限",
    [LANG_KO] = "타이어 압력 상한선",
    [LANG_PL] = "Górny limit ciśnienia w oponach",
};

const char* str_336[NUM_LANGUAGES] = {
    [LANG_EN] = "Tire pressure lower limit",
    [LANG_ZH] = "胎壓下限",
    [LANG_DE] = "Reifendruck Untergrenze",
    [LANG_FR] = "Limite inférieure de pression des pneus",
    [LANG_ES] = "Límite inferior de presión de los neumáticos",
    [LANG_IT] = "Limite inferiore della pressione dei pneumatici",
    [LANG_NL] = "Ondergrens van de bandenspanning",
    [LANG_JA] = "タイヤ空気圧下限",
    [LANG_KO] = "타이어 압력 하한선",
    [LANG_PL] = "Dolny limit ciśnienia w oponach",
};

const char* str_337[NUM_LANGUAGES] = {
    [LANG_EN] = "Please refer to the pressure range on the tire sidewall and setup a proper value of alarm.",
    [LANG_ZH] = "請參照輪胎側面上的壓力範圍，設置適當的警報值。",
    [LANG_DE] = "Bitte beziehen Sie sich auf den Druckbereich an der Reifenseitenwand und richten Sie einen geeigneten Alarmwert ein.",
    [LANG_FR] = "Veuillez vous référer à la plage de pression sur le flanc du pneu et configurer une valeur d'alarme appropriée.",
    [LANG_ES] = "Por favor, consulte el rango de presión en el flanco del neumático y configure un valor de alarma adecuado.",
    [LANG_IT] = "Si prega di fare riferimento all'intervallo di pressione sul fianco del pneumatico e impostare un valore di allarme appropriato.",
    [LANG_NL] = "Raadpleeg het drukbereik op de bandwang en stel een geschikte alarmwaarde in.",
    [LANG_JA] = "タイヤの側面にある圧力範囲を参照し、適切な警報値を設定してください。",
    [LANG_KO] = "타이어 측면의 압력 범위를 참조하여 적절한 경보 값을 설정하세요.",
    [LANG_PL] = "Proszę odnieść się do zakresu ciśnienia na bocznej ściance opony i ustawić odpowiednią wartość alarmu.",
};

const char* str_341[NUM_LANGUAGES] = {
    [LANG_EN] = "Front TPMS Rapid Deflation",
    [LANG_ZH] = "前胎壓監測系統快速洩氣",
    [LANG_DE] = "Schneller Druckabfall vorne TPMS",
    [LANG_FR] = "Déflation rapide TPMS avant",
    [LANG_ES] = "Desinflado rápido del TPMS delantero",
    [LANG_IT] = "Rapida deflazione TPMS anteriore",
    [LANG_NL] = "Snelle deflatie voorste TPMS",
    [LANG_JA] = "フロントTPMS急速減圧",
    [LANG_KO] = "앞 TPMS 급속 공기 빠짐",
    [LANG_PL] = "Szybkie opróżnienie przedniego TPMS",
};

const char* str_342[NUM_LANGUAGES] = {
    [LANG_EN] = "Rear TPMS Rapid Deflation",
    [LANG_ZH] = "後胎壓監測系統快速洩氣",
    [LANG_DE] = "Schneller Druckabfall hinten TPMS",
    [LANG_FR] = "Déflation rapide TPMS arrière",
    [LANG_ES] = "Desinflado rápido del TPMS trasero",
    [LANG_IT] = "Rapida deflazione TPMS posteriore",
    [LANG_NL] = "Snelle deflatie achterste TPMS",
    [LANG_JA] = "リアTPMS急速減圧",
    [LANG_KO] = "뒤 TPMS 급속 공기 빠짐",
    [LANG_PL] = "Szybkie opróżnienie tylnego TPMS",
};

const char* str_349[NUM_LANGUAGES] = {
    [LANG_EN] = "Trial ride has %d km remaining, please complete the service platform registration.",

#ifdef _WIN32
    [LANG_ZH] = "Trial ride has %d km remaining, please complete the service platform registration.",
#else
    [LANG_ZH] = "試騎還剩下 %d 公里，請完成 service platform 註冊。",
#endif

    [LANG_DE] = "Probefahrt hat noch %d km, bitte schließen Sie die Registrierung auf der service platform ab.",
    [LANG_FR] = "Il reste %d km d'essai, veuillez compléter l'inscription sur la service platform.",
    [LANG_ES] = "Quedan %d km de prueba, por favor complete el registro en la service platform.",
    [LANG_IT] = "Rimangono %d km di prova, si prega di completare la registrazione sulla service platform.",
    [LANG_NL] = "Proefrit heeft nog %d km, voltooi de registratie op het service platform.",

#ifdef _WIN32
    [LANG_JA] = "Trial ride has %d km remaining, please complete the service platform registration.",
#else
    [LANG_JA] = "試乗は残り %d kmです。service platformの登録を完了してください。",
#endif

    [LANG_KO] = "시범 주행이 %d km 남았습니다. service platform 등록을 완료하십시오.",
    [LANG_PL] = "Pozostało %d km jazdy próbnej, proszę dokończyć rejestrację na service platform.",
};

const char* str_350[NUM_LANGUAGES] = {
    [LANG_EN] = "Trial expired, eBike in off mode. Please complete service platform registration.",
    [LANG_ZH] = "試用已過期，eBike 處於 off mode。請完成 service platform 註冊。",
    [LANG_DE] = "Testzeitraum abgelaufen, eBike im off mode. Bitte schließen Sie die Registrierung auf der service platform ab.",
    [LANG_FR] = "Essai expiré, eBike en off mode. Veuillez compléter l'inscription sur la service platform.",
    [LANG_ES] = "Prueba expirada, eBike en off mode. Por favor complete el registro en la service platform.",
    [LANG_IT] = "Prova scaduta, eBike in off mode. Si prega di completare la registrazione sulla service platform.",
    [LANG_NL] = "Proefperiode verlopen, eBike in off mode. Voltooi de registratie op het service platform.",
    [LANG_JA] = "試用期限が切れました。eBikeはoff modeです。service platformの登録を完了してください。",
    [LANG_KO] = "체험 기간이 만료되었습니다. eBike는 off mode입니다. service platform 등록을 완료하십시오.",
    [LANG_PL] = "Okres próbny wygasł, eBike w off mode. Proszę dokończyć rejestrację na service platform.",
};

const char* str_352[NUM_LANGUAGES] = {
    [LANG_EN] = "After reset, this bike will not be identified by the paired device. Short press the power button to confirm.",
    [LANG_ZH] = "重置後，此自行車將無法被配對裝置識別。 請短按電源按鍵以確認。",
    [LANG_DE] = "Nach dem Zurücksetzen wird dieses Fahrrad vom gekoppelten Gerät nicht erkannt. Drücken Sie kurz die Einschalttaste, um zu bestätigen.",
    [LANG_FR] = "Après réinitialisation, ce vélo ne sera pas reconnu par l'appareil jumelé. Appuyez brièvement sur le bouton d’alimentation pour confirmer.",
    [LANG_ES] = "Después de restablecer, esta bicicleta no será reconocida por el dispositivo emparejado. Presiona brevemente el botón de encendido para confirmar.",
    [LANG_IT] = "Dopo il reset, questa bici non sarà riconosciuta dal dispositivo associato. Premi brevemente il pulsante di accensione per confermare.",
    [LANG_NL] = "Na het resetten wordt deze fiets niet herkend door het gekoppelde apparaat. Druk kort op de aan/uit-knop om te bevestigen.",
    [LANG_JA] = "リセット後、この自転車はほかのデバイスで認識されなくなります。電源ボタンを短押しして確認してください。",
    [LANG_KO] = "재설정 후, 이 자전거는 연결된 장치에서 인식되지 않습니다. 확인을 위해 전원 버튼을 짧게 누르세요.",
    [LANG_PL] = "Po zresetowaniu ten rower nie zostanie rozpoznany przez sparowane urządzenie. Naciśnij krótko przycisk zasilania, aby potwierdzić.",
};

const char* str_354[NUM_LANGUAGES] = {
    [LANG_EN] = "WARNING",
    [LANG_ZH] = "警告",
    [LANG_DE] = "WARNUNG",
    [LANG_FR] = "AVERTISSEMENT",
    [LANG_ES] = "ADVERTENCIA",
    [LANG_IT] = "AVVERTIMENTO",
    [LANG_NL] = "WAARSCHUWING",
    [LANG_JA] = "警告",
    [LANG_KO] = "경고",
    [LANG_PL] = "OSTRZEŻENIE",
};

const char* str_355[NUM_LANGUAGES] = {
    [LANG_EN] = "CAUTION",
    [LANG_ZH] = "注意",
    [LANG_DE] = "VORSICHT",
    [LANG_FR] = "PRUDENCE",
    [LANG_ES] = "PRECAUCIÓN",
    [LANG_IT] = "ATTENZIONE",
    [LANG_NL] = "LET OP",
    [LANG_JA] = "注意",
    [LANG_KO] = "주의",
    [LANG_PL] = "OSTROŻNOŚĆ",
};

const char* str_356[NUM_LANGUAGES] = {
    [LANG_EN] = "FRONT",
    [LANG_ZH] = "前",
    [LANG_DE] = "VORDERER",
    [LANG_FR] = "AVANT",
    [LANG_ES] = "DELANTERO",
    [LANG_IT] = "ANTERIORE",
    [LANG_NL] = "VOOR",
    [LANG_JA] = "フロント",
    [LANG_KO] = "전면",
    [LANG_PL] = "PRZÓD",
};

const char* str_357[NUM_LANGUAGES] = {
    [LANG_EN] = "REAR",
    [LANG_ZH] = "後",
    [LANG_DE] = "HINTERER",
    [LANG_FR] = "ARRIÈRE",
    [LANG_ES] = "TRASERO",
    [LANG_IT] = "POSTERIORE",
    [LANG_NL] = "ACHTER",
    [LANG_JA] = "リア",
    [LANG_KO] = "후면",
    [LANG_PL] = "TYŁ",
};

const char* str_358[NUM_LANGUAGES] = {
    [LANG_EN] = "Set the date",
    [LANG_ZH] = "設置日期",
    [LANG_DE] = "Datum einstellen",
    [LANG_FR] = "Définir la date",
    [LANG_ES] = "Establecer la fecha",
    [LANG_IT] = "Imposta la data",
    [LANG_NL] = "Stel de datum in",
    [LANG_JA] = "日付を設定",
    [LANG_KO] = "날짜 설정",
    [LANG_PL] = "Ustaw datę",
};

const char* str_359[NUM_LANGUAGES] = {
    [LANG_EN] = "Set the time",
    [LANG_ZH] = "設置時間",
    [LANG_DE] = "Uhrzeit einstellen",
    [LANG_FR] = "Régler l'heure",
    [LANG_ES] = "Establecer la hora",
    [LANG_IT] = "Imposta l'ora",
    [LANG_NL] = "Stel de tijd in",
    [LANG_JA] = "時刻を設定",
    [LANG_KO] = "시간 설정",
    [LANG_PL] = "Ustaw czas",
};

const char* str_360[NUM_LANGUAGES] = {
    [LANG_EN] = "Hardware version",
    [LANG_ZH] = "硬體版本",
    [LANG_DE] = "Hardware Version",
    [LANG_FR] = "Version du matériel",
    [LANG_ES] = "Versión de hardware",
    [LANG_IT] = "Versione hardware",
    [LANG_NL] = "Hardwareversie",
    [LANG_JA] = "ハードウェアバージョン",
    [LANG_KO] = "하드웨어 버전",
    [LANG_PL] = "Wersja sprzętu",
};

const char* str_361[NUM_LANGUAGES] = {
    [LANG_EN] = "Pairing enabled.",
    [LANG_ZH] = "配對已啟用。",
    [LANG_DE] = "Kopplung aktiviert.",
    [LANG_FR] = "Appairage activé.",
    [LANG_ES] = "Emparejamiento activado.",
    [LANG_IT] = "Accoppiamento abilitato.",
    [LANG_NL] = "Koppeling ingeschakeld.",
    [LANG_JA] = "ペアリングが有効になりました",
    [LANG_KO] = "페어링이 활성화되었습니다.",
    [LANG_PL] = "Parowanie włączone.",
};

const char* str_362[NUM_LANGUAGES] = {
    [LANG_EN] = "Function disabled.",
    [LANG_ZH] = "功能已停用。",
    [LANG_DE] = "Funktion deaktiviert.",
    [LANG_FR] = "Fonction désactivée.",
    [LANG_ES] = "Función desactivada.",
    [LANG_IT] = "Funzione disattivata.",
    [LANG_NL] = "Functie uitgeschakeld.",
    [LANG_JA] = "機能が無効になっています",
    [LANG_KO] = "기능이 비활성화되었습니다.",
    [LANG_PL] = "Funkcja wyłączona.",
};

const char* str_363[NUM_LANGUAGES] = {
    [LANG_EN] = "Serial number: %s",
    [LANG_ZH] = "序號: %s",
    [LANG_DE] = "Seriennummer: %s",
    [LANG_FR] = "Numéro de série: %s",
    [LANG_ES] = "Número de serie: %s",
    [LANG_IT] = "Numero di serie: %s",
    [LANG_NL] = "Serienummer: %s",
    [LANG_JA] = "シリアル番号: %s",
    [LANG_KO] = "일련번호: %s",
    [LANG_PL] = "Numer seryjny: %s",
};

const char* str_364[NUM_LANGUAGES] = {
    [LANG_EN] = "Reset successful!",
    [LANG_ZH] = "重置成功!",
    [LANG_DE] = "Zurücksetzen erfolgreich!",
    [LANG_FR] = "Réinitialisation réussie !",
    [LANG_ES] = "¡Restablecimiento exitoso!",
    [LANG_IT] = "Reset riuscito!",
    [LANG_NL] = "Reset succesvol!",
    [LANG_JA] = "リセットが完了しました",
    [LANG_KO] = "재설정 성공!",
    [LANG_PL] = "Reset zakończony pomyślnie!",
};

const char* str_365[NUM_LANGUAGES] = {
    [LANG_EN] = "Select the information to be displayed",
    [LANG_ZH] = "選擇想要顯示的資訊",
    [LANG_DE] = "Wählen Sie die anzuzeigenden Informationen aus",
    [LANG_FR] = "Sélectionnez les informations à afficher",
    [LANG_ES] = "Seleccione la información a mostrar",
    [LANG_IT] = "Seleziona le informazioni da visualizzare",
    [LANG_NL] = "Selecteer de informatie die moet worden weergegeven",
    [LANG_JA] = "表示したい情報を選択してください",
    [LANG_KO] = "표시할 정보를 선택하세요",
    [LANG_PL] = "Wybierz informacje do wyświetlenia",
};

const char* str_367[NUM_LANGUAGES] = {
    [LANG_EN] = "Disable Find My network? Short press the power button to confirm.",
    [LANG_ZH] = "停用 Find My network? 請短按電源按鍵以確認。",
    [LANG_DE] = "Find My network deaktivieren? Drücken Sie kurz die Einschalttaste, um zu bestätigen.",
    [LANG_FR] = "Désactiver le réseau Find My network? Appuyez brièvement sur le bouton d’alimentation pour confirmer.",
    [LANG_ES] = "¿Desactivar la red Find My network? Presiona brevemente el botón de encendido para confirmar.",
    [LANG_IT] = "Disattivare la rete Find My network? Premi brevemente il pulsante di accensione per confermare.",
    [LANG_NL] = "Find My network uitschakelen? Druk kort op de aan / uit - knop om te bevestigen.",
    [LANG_JA] = "Find My Network を無効にしますか？ 電源ボタンを短押しして確認してください。",
    [LANG_KO] = "Find My network를 비활성화하시겠습니까? 확인을 위해 전원 버튼을 짧게 누르세요.",
    [LANG_PL] = "Wyłączyć sieć Find My? Naciśnij krótko przycisk zasilania, aby potwierdzić.",
};

const char* str_368[NUM_LANGUAGES] = {
    [LANG_EN] = "Enable Find My network? Short press the power button to confirm.",
    [LANG_ZH] = "啟用 Find My network? 請短按電源按鍵以確認。",
    [LANG_DE] = "Find My network aktivieren? Drücken Sie kurz die Einschalttaste, um zu bestätigen.",
    [LANG_FR] = "Activer le réseau Find My network? Appuyez brièvement sur le bouton d’alimentation pour confirmer.",
    [LANG_ES] = "¿Activar la red Find My network? Presiona brevemente el botón de encendido para confirmar.",
    [LANG_IT] = "Attivare la rete Find My network? Premi brevemente il pulsante di accensione per confermare.",
    [LANG_NL] = "Find My network inschakelen? Druk kort op de aan / uit - knop om te bevestigen.",
    [LANG_JA] = "Find My Network を有効にしますか？電源ボタンを短押しして確認してください。",
    [LANG_KO] = "Find My network를 활성화하시겠습니까? 확인을 위해 전원 버튼을 짧게 누르세요.",
    [LANG_PL] = "Włączyć sieć Find My? Naciśnij krótko przycisk zasilania, aby potwierdzić.",
};

const char* str_369[NUM_LANGUAGES] = {
    [LANG_EN] = "Function enabled.",
    [LANG_ZH] = "功能已啟用。",
    [LANG_DE] = "Funktion aktiviert.",
    [LANG_FR] = "Fonction activée.",
    [LANG_ES] = "Función activada.",
    [LANG_IT] = "Funzione abilitata.",
    [LANG_NL] = "Functie ingeschakeld.",
    [LANG_JA] = "機能が有効になりました。",
    [LANG_KO] = "기능이 활성화되었습니다.",
    [LANG_PL] = "Funkcja włączona.",
};

const char* str_371[NUM_LANGUAGES] = {
    [LANG_EN] = "Back",
    [LANG_ZH] = "返回",
    [LANG_DE] = "Zurück",
    [LANG_FR] = "Retour",
    [LANG_ES] = "Regresar",
    [LANG_IT] = "Indietro",
    [LANG_NL] = "Terug",
    [LANG_JA] = "戻る",
    [LANG_KO] = "돌아가기",
    [LANG_PL] = "Wróć",
};

const char* str_374[NUM_LANGUAGES] = {
    [LANG_EN] = "Gear",
    [LANG_ZH] = "檔位",
    [LANG_DE] = "Gang",
    [LANG_FR] = "Rapport",
    [LANG_ES] = "Piñon",
    [LANG_IT] = "Rapporto del cambio",
    [LANG_NL] = "Tandwiel",
    [LANG_JA] = "ギア",
    [LANG_KO] = "기어",
    [LANG_PL] = "Zębatka",
};

const char* str_375[NUM_LANGUAGES] = {
    [LANG_EN] = "Auto mode",
    [LANG_ZH] = "自動模式",
    [LANG_DE] = "Automatikmodus",
    [LANG_FR] = "Mode automatique",
    [LANG_ES] = "Modo automático",
    [LANG_IT] = "Modalità automatica",
    [LANG_NL] = "Automatische modus",
    [LANG_JA] = "自動モード",
    [LANG_KO] = "자동 모드",
    [LANG_PL] = "Tryb automatyczny",
};

const char* str_376[NUM_LANGUAGES] = {
    [LANG_EN] = "Manual mode",
    [LANG_ZH] = "手動模式",
    [LANG_DE] = "Manueller Modus",
    [LANG_FR] = "Mode manuel",
    [LANG_ES] = "Modo manual",
    [LANG_IT] = "Modalità manuale",
    [LANG_NL] = "Handmatige modus",
    [LANG_JA] = "手動モード",
    [LANG_KO] = "수동 모드",
    [LANG_PL] = "Tryb ręczny",
};

const char* str_379[NUM_LANGUAGES] = {
    [LANG_EN] = "Main battery level",
    [LANG_ZH] = "主電池電量",
    [LANG_DE] = "Ladestand Hauptakku",
    [LANG_FR] = "Niveau de la batterie principale",
    [LANG_ES] = "Nivel de batería principal",
    [LANG_IT] = "Livello della batteria principale",
    [LANG_NL] = "Hoofdbatterijniveau",
    [LANG_JA] = "メインバッテリー残量",
    [LANG_KO] = "주 배터리 수준",
    [LANG_PL] = "Poziom naładowania akumulatora głównego",
};

const char* str_380[NUM_LANGUAGES] = {
    [LANG_EN] = "Sub battery level",
    [LANG_ZH] = "副電池電量",
    [LANG_DE] = "Ladestand Zusatzakku",
    [LANG_FR] = "Niveau de la batterie secondaire",
    [LANG_ES] = "Nivel de batería secundaria",
    [LANG_IT] = "Livello della batteria supplementare",
    [LANG_NL] = "Niveau van de secundaire batterij",
    [LANG_JA] = "サブバッテリー残量",
    [LANG_KO] = "보조 배터리 수준",
    [LANG_PL] = "Poziom naładowania akumulatora pomocniczego",
};

const char* str_382[NUM_LANGUAGES] = {
    [LANG_EN] = "Model ID",
    [LANG_ZH] = "型號 ID",
    [LANG_DE] = "Modell-ID",
    [LANG_FR] = "ID du modèle",
    [LANG_ES] = "ID del modelo",
    [LANG_IT] = "ID modello",
    [LANG_NL] = "Model-ID",
    [LANG_JA] = "モデル ID",
    [LANG_KO] = "모델 ID",
    [LANG_PL] = "ID modelu",
};

const char* str_383[NUM_LANGUAGES] = {
    [LANG_EN] = "Unknown",
    [LANG_ZH] = "未知",
    [LANG_DE] = "Unbekannt",
    [LANG_FR] = "Inconnu",
    [LANG_ES] = "Desconocido",
    [LANG_IT] = "Sconosciuto",
    [LANG_NL] = "Onbekend",
    [LANG_JA] = "不明",
    [LANG_KO] = "알 수 없음",
    [LANG_PL] = "Nieznany",
};

const char* str_384[NUM_LANGUAGES] = {
    [LANG_EN] = "FLAT FRONT TIRE",
    [LANG_ZH] = "前輪胎快速漏氣",
    [LANG_DE] = "PLATTER VORDERREIFEN",
    [LANG_FR] = "PNEU AVANT CREVÉ",
    [LANG_ES] = "NEUMÁTICO DELANTERO DESINFLADO",
    [LANG_IT] = "PNEUMATICO ANTERIORE FORATO",
    [LANG_NL] = "PLATTE VOORBAND",
    [LANG_JA] = "フロントタイヤに空気漏れを検出しました",
    [LANG_KO] = "펑크 난 앞타이어",
    [LANG_PL] = "OPONA PRZEDNIA PRZEBITA",
};

const char* str_385[NUM_LANGUAGES] = {
    [LANG_EN] = "FLAT REAR TIRE",
    [LANG_ZH] = "後輪胎快速漏氣",
    [LANG_DE] = "PLATTER HINTERREIFEN",
    [LANG_FR] = "PNEU ARRIÈRE CREVÉ",
    [LANG_ES] = "NEUMÁTICO TRASERO DESINFLADO",
    [LANG_IT] = "PNEUMATICO POSTERIORE FORATO",
    [LANG_NL] = "PLATTE ACHTERBAND",
    [LANG_JA] = "リアタイヤに空気漏れを検出しました",
    [LANG_KO] = "펑크 난 뒷타이어",
    [LANG_PL] = "OPONA TYLNA PRZEBITA",
};

const char* str_386[NUM_LANGUAGES] = {
    [LANG_EN] = "Charger detected",
    [LANG_ZH] = "已偵測到充電器",
    [LANG_DE] = "Ladegerät Erkannt",
    [LANG_FR] = "Chargeur Détecté",
    [LANG_ES] = "Cargador Detectado",
    [LANG_IT] = "Caricatore Rilevato",
    [LANG_NL] = "Lader Gedetecteerd",
    [LANG_JA] = "充電器が検出されました",
    [LANG_KO] = "충전기 감지됨",
    [LANG_PL] = "Ładowarka Wykryta",
};

const char* str_387[NUM_LANGUAGES] = {
    [LANG_EN] = "EnergyPak status checking",
    [LANG_ZH] = "正在檢查 EnergyPak 狀態",
    [LANG_DE] = "Überprüfung Akku Status",
    [LANG_FR] = "Vérification de l'état de l'EnergyPak",
    [LANG_ES] = "Comprobando el estado del EnergyPak",
    [LANG_IT] = "Controllo dello stato della batteria",
    [LANG_NL] = "EnergyPak-status controleren",
    [LANG_JA] = "EnergyPak の状態を確認しています",
    [LANG_KO] = "EnergyPak 상태 확인 중",
    [LANG_PL] = "Sprawdzanie stanu EnergyPak",
};

const char* str_388[NUM_LANGUAGES] = {
    [LANG_EN] = "Main EnergyPak charging",
    [LANG_ZH] = "主 EnergyPak 充電中",
    [LANG_DE] = "Hauptakku Wird Geladen",
    [LANG_FR] = "Chargement de l'EnergyPak Principal",
    [LANG_ES] = "Cargando el EnergyPak Principal",
    [LANG_IT] = "Ricarica della batteria principale",
    [LANG_NL] = "Hoofd-EnergyPak Opladen",
    [LANG_JA] = "メイン EnergyPak 充電中",
    [LANG_KO] = "주 EnergyPak 충전 중",
    [LANG_PL] = "Ładowanie głównego EnergyPak",
};

const char* str_389[NUM_LANGUAGES] = {
    [LANG_EN] = "Sub EnergyPak charging",
    [LANG_ZH] = "副 EnergyPak 充電中",
    [LANG_DE] = "Zusatzakku Wird Geladen",
    [LANG_FR] = "Chargement de l'EnergyPak Secondaire",
    [LANG_ES] = "Cargando el EnergyPak Secundario",
    [LANG_IT] = "Ricarica della batteria supplementare",
    [LANG_NL] = "Sub-EnergyPak Opladen",
    [LANG_JA] = "サブ EnergyPak 充電中",
    [LANG_KO] = "보조 EnergyPak 충전 중",
    [LANG_PL] = "Ładowanie pomocniczego EnergyPak",
};

const char* str_390[NUM_LANGUAGES] = {
    [LANG_EN] = "EnergyPak fully charged",
    [LANG_ZH] = "EnergyPak 已完全充電",
    [LANG_DE] = "Akku Vollständig Geladen",
    [LANG_FR] = "EnergyPak Complètement Chargé",
    [LANG_ES] = "EnergyPak Completamente Cargado",
    [LANG_IT] = "Batteria Completamente Carica",
    [LANG_NL] = "EnergyPak Volledig Opgeladen",
    [LANG_JA] = "EnergyPak が満充電になりました",
    [LANG_KO] = "EnergyPak 완전히 충전됨",
    [LANG_PL] = "EnergyPak w pełni naładowany",
};

const char* str_394[NUM_LANGUAGES] = {
    [LANG_EN] = "BATTERY OVERHEATED",
    [LANG_ZH] = "電池過熱",
    [LANG_DE] = "AKKU ÜBERHITZT",
    [LANG_FR] = "BATTERIE SURCHAUFFÉE",
    [LANG_ES] = "BATERÍA SOBRECALENTADA",
    [LANG_IT] = "BATTERIA SURRISCALDATA",
    [LANG_NL] = "BATTERIJ OVERVERHIT",
    [LANG_JA] = "バッテリーが過熱しています",
    [LANG_KO] = "배터리 과열됨",
    [LANG_PL] = "Akumulator PRZEGRZANY",
};

const char* str_395[NUM_LANGUAGES] = {
    [LANG_EN] = "E-Lock",
    [LANG_ZH] = "電子鎖",
    [LANG_DE] = "E-Lock",
    [LANG_FR] = "Verrouillage électronique",
    [LANG_ES] = "E-Lock",
    [LANG_IT] = "Blocco elettronico",
    [LANG_NL] = "E-Lock",
    [LANG_JA] = "電子ロック",
    [LANG_KO] = "전자 잠금",
    [LANG_PL] = "E-Lock",
};

const char* str_396[NUM_LANGUAGES] = {
    [LANG_EN] = "Lock My eBike",
    [LANG_ZH] = "立即上鎖",
    [LANG_DE] = "Bike sperren",
    [LANG_FR] = "Verrouiller mon eBike",
    [LANG_ES] = "Bloquear mi eBike",
    [LANG_IT] = "Blocca la mia eBike",
    [LANG_NL] = "Vergrendel Mijn Fiets",
    [LANG_JA] = "すぐにロック",
    [LANG_KO] = "즉시 잠금",
    [LANG_PL] = "Zablokuj eBike",
};

const char* str_397[NUM_LANGUAGES] = {
    [LANG_EN] = "Auto Lock",
    [LANG_ZH] = "自動上鎖",
    [LANG_DE] = "Automatische Sperre",
    [LANG_FR] = "Verrouillage automatique",
    [LANG_ES] = "Bloqueo automático",
    [LANG_IT] = "Blocco Automatico",
    [LANG_NL] = "Auto Lock",
    [LANG_JA] = "自動ロック",
    [LANG_KO] = "자동 잠금",
    [LANG_PL] = "Automatyczne blokowanie",
};

const char* str_398[NUM_LANGUAGES] = {
    [LANG_EN] = "Incorrect Code",
    [LANG_ZH] = "密碼錯誤",
    [LANG_DE] = "Falscher Code",
    [LANG_FR] = "Code incorrect",
    [LANG_ES] = "Código incorrecto",
    [LANG_IT] = "Codice Errato",
    [LANG_NL] = "Onjuiste code",
    [LANG_JA] = "パスワードが間違っています",
    [LANG_KO] = "비밀번호 오류",
    [LANG_PL] = "Błędny kod",
};

const char* str_399[NUM_LANGUAGES] = {
    [LANG_EN] = "Enter Code",
    [LANG_ZH] = "輸入密碼",
    [LANG_DE] = "Code eingeben",
    [LANG_FR] = "Entrez le code",
    [LANG_ES] = "Introduzca el código",
    [LANG_IT] = "Inserisci il Codice",
    [LANG_NL] = "Voer Code In",
    [LANG_JA] = "パスワードを入力してください",
    [LANG_KO] = "비밀번호 입력",
    [LANG_PL] = "Wprowadź kod",
};

const char* str_400[NUM_LANGUAGES] = {
    [LANG_EN] = "Power Lock",
    [LANG_ZH] = "開機上鎖",
    [LANG_DE] = "Sperrfunktion",
    [LANG_FR] = "Verrou d'alimentation",
    [LANG_ES] = "Bloqueo de Energía",
    [LANG_IT] = "Blocco Alimentazione",
    [LANG_NL] = "Power Lock",
    [LANG_JA] = "起動時ロック",
    [LANG_KO] = "시동 시 잠금",
    [LANG_PL] = "Blokada zasilania",
};

const char* str_401[NUM_LANGUAGES] = {
    [LANG_EN] = "Operation Sound",
    [LANG_ZH] = "提示音效",
    [LANG_DE] = "Betriebsgeräusch",
    [LANG_FR] = "Son opération",
    [LANG_ES] = "Sonido de operación",
    [LANG_IT] = "Suono Operativo",
    [LANG_NL] = "Geluid bij bediening",
    [LANG_JA] = "サウンド通知",
    [LANG_KO] = "소리 알림",
    [LANG_PL] = "Dźwięk działania",
};

const char* str_402[NUM_LANGUAGES] = {
    [LANG_EN] = "Motion Alarm",
    [LANG_ZH] = "移動警報",
    [LANG_DE] = "Bewegungsalarm",
    [LANG_FR] = "Alarme Mouvement",
    [LANG_ES] = "Alarma de movimiento",
    [LANG_IT] = "Allarme Movimento",
    [LANG_NL] = "Bewegingsalarm",
    [LANG_JA] = "移動アラーム",
    [LANG_KO] = "이동 경보",
    [LANG_PL] = "Alarm ruchu",
};

const char* str_403[NUM_LANGUAGES] = {
    [LANG_EN] = "Are you ready to lock your eBike?",
    [LANG_ZH] = "您確定要上鎖 eBike?",
    [LANG_DE] = "Möchten Sie das Bike jetzt sperren?",
    [LANG_FR] = "Êtes-vous prêt à verrouiller votre eBike ?",
    [LANG_ES] = "¿Está seguro de que desea bloquear su eBike?",
    [LANG_IT] = "Sei sicuro di voler bloccare la tua eBike?",
    [LANG_NL] = "Ben je klaar om je fiets te vergrendelen?",
    [LANG_JA] = "Eバイクをロックしますか？",
    [LANG_KO] = "귀하는 eBike를 잠그시겠습니까?",
    [LANG_PL] = "Czy jesteś gotowy zablokować swój rower?",
};

const char* str_404[NUM_LANGUAGES] = {
    [LANG_EN] = "After three incorrect unlock attempts, please wait one minute before trying again.",
    [LANG_ZH] = "解鎖失敗三次，請等待一分鐘後再嘗試。",
    [LANG_DE] = "Nach drei fehlerhaften Eingabeversuchen, bitte eine Minute warten, bevor Sie es erneut versuchen.",
    [LANG_FR] = "Après trois tentatives de déverrouillage incorrectes, veuillez attendre une minute avant de réessayer.",
    [LANG_ES] = "Después de tres intentos de desbloqueo incorrectos, espere un minuto antes de intentarlo de nuevo.",
    [LANG_IT] = "Dopo tre tentativi di sblocco non corretti, attendere un minuto prima di riprovare.",
    [LANG_NL] = "Na drie foutieve pogingen om te ontgrendelen, wacht één minuut voordat je het opnieuw probeert.",
    [LANG_JA] = "解除に3回失敗しました。1分後に再試行してください。",
    [LANG_KO] = "잠금 해제 시도가 세 번 실패했습니다. 1분 후에 다시 시도해 주세요.",
    [LANG_PL] = "Po trzech nieudanych próbach odblokowania, proszę poczekać jedną minutę przed ponowną próbą.",
};

const char* str_405[NUM_LANGUAGES] = {
    [LANG_EN] = "Enter your personal 4-digit code to unlock this eBike.",
    [LANG_ZH] = "請輸入4位密碼以解鎖您的 eBike。",
    [LANG_DE] = "Geben Sie den 4-stelligen Code ein, um dieses Bike zu entsperren.",
    [LANG_FR] = "Veuillez entrer votre code personnel à 4 chiffres pour déverrouiller cet eBike.",
    [LANG_ES] = "Ingrese su código personal de 4 dígitos para desbloquear este eBike.",
    [LANG_IT] = "Inserisci il tuo codice personale a 4 cifre per sbloccare questa eBike.",
    [LANG_NL] = "Voer je persoonlijke 4-cijferige code in om deze e-bike te ontgrendelen.",
    [LANG_JA] = "Eバイクのロック解除には4桁のパスコードを入力してください。",
    [LANG_KO] = "귀하의 eBike를 잠금 해제하기 위해 4자리 비밀번호를 입력하십시오.",
    [LANG_PL] = "Wprowadź swój osobisty 4-cyfrowy kod, aby odblokować rower.",
};

const char* str_406[NUM_LANGUAGES] = {
    [LANG_EN] = "Your eBike will lock in %d seconds. Press any key to cancel.",

#ifdef _WIN32
    [LANG_ZH] = "Your eBike will lock in %d seconds. Press any key to cancel.",
#else
    [LANG_ZH] = "eBike 將在 %d 秒內上鎖，請按任意鍵取消。",
#endif

    [LANG_DE] = "Ihr eBike wird in %d Sekunden gesperrt. Drücken Sie eine beliebige Taste, um abzubrechen.",
    [LANG_FR] = "Votre eBike se verrouillera dans %d secondes. Appuyez sur n'importe quelle touche pour annuler.",
    [LANG_ES] = "Su eBike se bloqueará en %d segundos. Presione cualquier tecla para cancelar.",
    [LANG_IT] = "Il tuo eBike si bloccherà tra %d secondi. Premi qualsiasi tasto per annullare.",
    [LANG_NL] = "Je e-bike wordt vergrendeld over %d seconden. Druk op een willekeurige toets om te annuleren.",

#ifdef _WIN32
    [LANG_JA] = "Your eBike will lock in %d seconds. Press any key to cancel.",
    [LANG_KO] = "Your eBike will lock in %d seconds. Press any key to cancel.",
#else
    [LANG_JA] = "Eバイクは%d秒後にロックされます。任意のキーを押すとキャンセルできます。",
    [LANG_KO] = "eBike는 %d초 후에 잠깁니다. 취소하려면 아무 키나 누르십시오.",
#endif

    [LANG_PL] = "Twój rower zostanie zablokowany za %d sekund. Naciśnij dowolny klawisz, aby anulować.",
};

const char* str_407[NUM_LANGUAGES] = {
    [LANG_EN] = "This eBike is locked. Please unlock before use.",
    [LANG_ZH] = "eBike 已上鎖，請解鎖後使用。",
    [LANG_DE] = "Dieses Bike ist gesperrt. Bitte entsperren Sie es vor der Benutzung.",
    [LANG_FR] = "Le eBike est verrouillé. Veuillez le déverrouiller avant utilisation.",
    [LANG_ES] = "Esta eBike está bloqueada. Por favor, desbloquee antes de usar.",
    [LANG_IT] = "Questa eBike è bloccata. Si prega di sbloccarla prima dell'uso.",
    [LANG_NL] = "Deze fiets is vergrendeld. Ontgrendel eerst voordat je hem gebruikt.",
    [LANG_JA] = "Eバイクがロックされています。走行する前に解除してください。",
    [LANG_KO] = "eBike이 잠겨 있습니다. 사용 전에 잠금을 해제하십시오.",
    [LANG_PL] = "Ten rower jest zablokowany. Proszę odblokować przed użyciem.",
};

const char* str_408[NUM_LANGUAGES] = {
    [LANG_EN] = "Lock up every time you press the power button.",
    [LANG_ZH] = "開機時自動進入上鎖狀態。",
    [LANG_DE] = "Automatisch sperren, wenn das Ebike gestartet wird.",
    [LANG_FR] = "Verrouillez à chaque fois que vous appuyez sur le bouton d'alimentation.",
    [LANG_ES] = "Bloquear cada vez que presione el botón de encendido.",
    [LANG_IT] = "Blocco automatico all'accensione.",
    [LANG_NL] = "Vergrendel automatisch elke keer als je op de aan/uit-knop drukt.",
    [LANG_JA] = "電源ボタンを押すとロックする",
    [LANG_KO] = "시동 시 자동으로 잠금 상태로 전환합니다.",
    [LANG_PL] = "Zablokuj przy każdym naciśnięciu przycisku zasilania.",
};

const char* str_409[NUM_LANGUAGES] = {
    [LANG_EN] = "Please select how long your eBike can be untouched before it locks automatically. Don’t worry we’ll give you a heads-up before it does, so you can cancel if needed.",
    [LANG_ZH] = "選擇無操作自動上鎖的等待時間，上鎖前會提醒，按任意鍵可取消。",
    [LANG_DE] = "Bitte wählen Sie aus, wie lange Ihr eBike unberührt bleiben kann, bevor es sich automatisch verriegelt. Keine Sorge, wir werden Sie vorher benachrichtigen, damit Sie dies bei Bedarf abbrechen können.",
    [LANG_FR] = "Veuillez sélectionner combien de temps votre eBike peut rester sans utilisation avant de se verrouiller automatiquement. Ne vous inquiétez pas, nous vous avertirons avant que cela ne se produise, afin que vous puissiez annuler si nécessaire.",
    [LANG_ES] = "Por favor, seleccione cuánto tiempo puede estar su eBike sin ser utilizada antes de bloquearse automáticamente. No se preocupe, le avisaremos antes de que se bloquee, para que pueda cancelar si es necesario.",
    [LANG_IT] = "Selezionare dopo quanti secondi di inattività la tua eBike si bloccherà automaticamente. Non preoccuparti, ti avviseremo prima che accada, così potrai annullare se necessario.",
    [LANG_NL] = "Selecteer hoe lang je fiets onaangeraakt mag blijven voordat deze automatisch vergrendelt. Geen zorgen — we geven je een seintje voordat het gebeurt, zodat je het eventueel kunt annuleren.",
    [LANG_JA] = "無操作時の自動ロックまでの待機時間を設定してください。ロック前に通知があり、その際に任意のキーでキャンセルできます。",
    [LANG_KO] = "작동 없이 자동 잠금 대기 시간을 선택하세요. 잠금 전에 알림이 제공되며, 아무 키나 누르면 취소됩니다.",
    [LANG_PL] = "Proszę wybrać, jak długo Twój rower może pozostać niezablokowany, zanim zablokuje się automatycznie. Nie martw się, poinformujemy Cię z wyprzedzeniem, abyś mógł anulować, jeśli zajdzie taka potrzeba.",
};

const char* str_410[NUM_LANGUAGES] = {
    [LANG_EN] = "Seconds",
    [LANG_ZH] = "秒",
    [LANG_DE] = "Sekunden",
    [LANG_FR] = "Seconde",
    [LANG_ES] = "Unidad",
    [LANG_IT] = "Secondi",
    [LANG_NL] = "Seconde",
    [LANG_JA] = "秒",
    [LANG_KO] = "초",
    [LANG_PL] = "Sekunda",
};

const char* str_411[NUM_LANGUAGES] = {
    [LANG_EN] = "Reminder",
    [LANG_ZH] = "提示",
    [LANG_DE] = "Erinnerung",
    [LANG_FR] = "Rappel",
    [LANG_ES] = "Recordatorio",
    [LANG_IT] = "Promemoria",
    [LANG_NL] = "Herinnering",
    [LANG_JA] = "提示",
    [LANG_KO] = "알림",
    [LANG_PL] = "Powiadomienie",
};

const char* str_412[NUM_LANGUAGES] = {
    [LANG_EN] = "E-Lock Settings",
    [LANG_ZH] = "電子鎖設定",
    [LANG_DE] = "E-Lock-Einstellungen",
    [LANG_FR] = "Paramètres de verrouillage électronique",
    [LANG_ES] = "Configuraciones de E-Lock",
    [LANG_IT] = "Impostazioni E-Lock",
    [LANG_NL] = "E-Lock Instellingen",
    [LANG_JA] = "電子ロック設定",
    [LANG_KO] = "전자 잠금 설정",
    [LANG_PL] = "Ustawienia E-Lock",
};

const char* str_413[NUM_LANGUAGES] = {
    [LANG_EN] = "Off",
    [LANG_ZH] = "關閉",
    [LANG_DE] = "Ausgeschaltet",
    [LANG_FR] = "Désactivé",
    [LANG_ES] = "Apagado",
    [LANG_IT] = "Disattivato",
    [LANG_NL] = "Uit",
    [LANG_JA] = "オフ",
    [LANG_KO] = "끔",
    [LANG_PL] = "Wyłączone",
};

const char* str_414[NUM_LANGUAGES] = {
    [LANG_EN] = "LIGHT ERROR",
    [LANG_ZH] = "車燈錯誤",
    [LANG_DE] = "Lichtfehler",
    [LANG_FR] = "ERREUR DE FEU",
    [LANG_ES] = "ERROR DE LUZ",
    [LANG_IT] = "ERRORE LUCE",
    [LANG_NL] = "LICHTFOUT",
    [LANG_JA] = "ライトエラー",
    [LANG_KO] = "조명 오류",
    [LANG_PL] = "BŁĄD OŚWIETLENIA",
};

const char* str_415[NUM_LANGUAGES] = {
    [LANG_EN] = "ANT+ Broadcast",
    [LANG_ZH] = "ANT+ 廣播",
    [LANG_DE] = "ANT+ Übertragung",
    [LANG_FR] = "Diffusion ANT+",
    [LANG_ES] = "Transmisión ANT+",
    [LANG_IT] = "Trasmissione ANT+",
    [LANG_NL] = "ANT+ Uitzending",
    [LANG_JA] = "ANT+ ブロードキャスト",
    [LANG_KO] = "ANT+ 브로드캐스트",
    [LANG_PL] = "Transmisja ANT+",
};

const char* str_416[NUM_LANGUAGES] = {
    [LANG_EN] = "Do you want to allow compatible devices to receive data via ANT+?",
    [LANG_ZH] = "您是否要允許相容裝置透過 ANT+ 接收資料?",
    [LANG_DE] = "Möchten Sie kompatiblen Geräten erlauben, Daten über ANT+ zu empfangen?",
    [LANG_FR] = "Voulez-vous permettre aux appareils compatibles de recevoir des données via ANT+?",
    [LANG_ES] = "¿Desea permitir que los dispositivos compatibles reciban datos a través de ANT+?",
    [LANG_IT] = "Vuole consentire ai dispositivi compatibili di ricevere dati tramite ANT+?",
    [LANG_NL] = "Wilt u toestaan dat compatibele apparaten gegevens ontvangen via ANT+?",
    [LANG_JA] = "対応デバイスが ANT+ でデータを受信することを許可しますか？",
    [LANG_KO] = "호환되는 장치가 ANT+를 통해 데이터를 수신하도록 허용하시겠습니까?",
    [LANG_PL] = "Czy chcesz zezwolić kompatybilnym urządzeniom na odbieranie danych poprzez ANT+?",
};

const char* str_417[NUM_LANGUAGES] = {
    [LANG_EN] = "This accessory is already paired. Do you want to remove it and pair a new one?",
    [LANG_ZH] = "這個配件已經配對。您是否要移除它並配對新的配件?",
    [LANG_DE] = "Dieses Zubehör ist bereits gekoppelt. Möchten Sie es entfernen und ein neues koppeln?",
    [LANG_FR] = "Cet accessoire est déjà appairé. Souhaitez-vous le retirer et en appairer un nouveau?",
    [LANG_ES] = "Este accesorio ya está emparejado. ¿Desea eliminarlo y emparejar uno nuevo?",
    [LANG_IT] = "Questo accessorio è già accoppiato. Vuoi rimuoverlo e accoppiare uno nuovo?",
    [LANG_NL] = "Deze accessoire is al gekoppeld. Wilt u het verwijderen en een nieuw accessoire koppelen?",
    [LANG_JA] = "このアクセサリーはすでにペアリングされています。削除して新しいアクセサリーとペアリングしますか?",
    [LANG_KO] = "이 액세서리가 이미 페어링되었습니다. 제거하고 새 액세서리를 페어링하시겠습니까?",
    [LANG_PL] = "To akcesorium jest już sparowane. Czy chcesz je usunąć i sparować nowe?",
};

const char* str_418[NUM_LANGUAGES] = {
    [LANG_EN] = "Brightness Mode",
    [LANG_ZH] = "背光模式",
    [LANG_DE] = "Helligkeitsmodus",
    [LANG_FR] = "Mode de luminosité",
    [LANG_ES] = "Modo de brillo",
    [LANG_IT] = "Modalità luminosità",
    [LANG_NL] = "Licht modus",
    [LANG_JA] = "バックライトモード",
    [LANG_KO] = "밝기 모드",
    [LANG_PL] = "Tryb jasności",
};

const char* str_419[NUM_LANGUAGES] = {
    [LANG_EN] = "Day Brightness",
    [LANG_ZH] = "日間亮度",
    [LANG_DE] = "Tageshelligkeit",
    [LANG_FR] = "Luminosité jour",
    [LANG_ES] = "Brillo diurno",
    [LANG_IT] = "Luminosità giorno",
    [LANG_NL] = "Dag",
    [LANG_JA] = "昼間の輝度",
    [LANG_KO] = "주간 밝기",
    [LANG_PL] = "Jasność dzienna",
};

const char* str_420[NUM_LANGUAGES] = {
    [LANG_EN] = "Night Brightness",
    [LANG_ZH] = "夜間亮度",
    [LANG_DE] = "Nachthelligkeit",
    [LANG_FR] = "Luminosité nuit",
    [LANG_ES] = "Brillo nocturno",
    [LANG_IT] = "Luminosità notte",
    [LANG_NL] = "Nacht",
    [LANG_JA] = "夜間の輝度",
    [LANG_KO] = "야간 밝기",
    [LANG_PL] = "Jasność nocna",
};

const char* str_421[NUM_LANGUAGES] = {
    [LANG_EN] = "Choose a brightness mode that either adjusts automatically or remains constant.",
    [LANG_ZH] = "選擇自動或固定亮度的背光模式",
    [LANG_DE] = "Wählen Sie einen Helligkeitsmodus: Automatisch adaptiv, oder konstant.",
    [LANG_FR] = "Sélectionnez un mode de luminosité automatique ou constant.",
    [LANG_ES] = "Selecciona un modo de brillo automático o constante.",
    [LANG_IT] = "Seleziona una modalità di luminosità automatica o fissa.",
    [LANG_NL] = "Kies een lichtmodus: automatisch of vast.",
    [LANG_JA] = "自動または固定輝度のバックライトモードを選択してください",
    [LANG_KO] = "자동 조절 또는 고정 밝기 모드를 선택하세요",
    [LANG_PL] = "Wybierz tryb jasności: automatyczny lub stały.",
};

const char* str_422[NUM_LANGUAGES] = {
    [LANG_EN] = "Welcome! This eBike is currently in a pending activation state. Please complete activation via the Ride Control App to access full functionality.",
    [LANG_ZH] = "歡迎! 這台電動自行車目前處於待啟動狀態。請透過 Ride Control App 完成啟動，以使用完整功能。",
    [LANG_DE] = "Willkommen! Dieses Ebike wurde noch nicht 'aktiviert'. Nutzen Sie die RideControl-App, um das Ebike zu aktivieren und weitere Funktion zu erhalten.",
    [LANG_FR] = "Bienvenue ! Ce eBike est actuellement dans un état d'activation en attente. Veuillez compléter l'activation via l'application Ride Control pour accéder à toutes les fonctionnalités.",
    [LANG_ES] = "¡Bienvenido! Esta eBike se encuentra actualmente en un estado de activación pendiente. Por favor, complete la activación a través de la aplicación Ride Control para acceder a todas las funciones.",
    [LANG_IT] = "Benvenuto! Questa eBike è attualmente in stato di attesa di attivazione. Si prega di completare l'attivazione tramite l'app Ride Control per accedere a tutte le funzionalità.",
    [LANG_NL] = "Welkom! Deze eBike bevindt zich momenteel in de status 'activatie in afwachting'. Voltooi de activatie via de Ride Control App om toegang te krijgen tot alle functies.",
    [LANG_JA] = "ようこそ！このEバイクは現在、起動待機状態です。Ride Controlアプリでアクティベーションを完了し、全機能を有効にしてください。",
    [LANG_KO] = "환영합니다! 이 eBike는 현재 활성화 대기 상태입니다. Ride Control App을 통해 활성화를 완료하여 전체 기능을 이용하십시오.",
    [LANG_PL] = "Witamy! Ten rower jest obecnie w stanie oczekującym na aktywację. Proszę zakończyć aktywację za pomocą aplikacji Ride Control, aby uzyskać pełną funkcjonalność.",
};

const char* str_423[NUM_LANGUAGES] = {
    [LANG_EN] = "E-Shift Adjustments",
    [LANG_ZH] = "E-Shift 調整",
    [LANG_DE] = "E-Shift Feineinstellung",
    [LANG_FR] = "Ajustement E-Shift",
    [LANG_ES] = "Ajuste de E-Shift",
    [LANG_IT] = "Regolazione E-Shift",
    [LANG_NL] = "E-Shift Aanpassing",
    [LANG_JA] = "E-Shift 調整",
    [LANG_KO] = "E-Shift 조정",
    [LANG_PL] = "Regulacja funkcji E-Shift",
};

const char* str_424[NUM_LANGUAGES] = {
    [LANG_EN] = "Do you want to adjust now?",
    [LANG_ZH] = "您現在要進行調整嗎？",
    [LANG_DE] = "Möchten Sie die E-Schaltung einstellen?",
    [LANG_FR] = "Souhaitez-vous effectuer un réglage fin maintenant ?",
    [LANG_ES] = "¿Desea realizar un ajuste fino ahora?",
    [LANG_IT] = "Vuole effettuare la regolazione adesso?",
    [LANG_NL] = "Wilt u nu afstellingen verfijnen?",
    [LANG_JA] = "調整を行いますか？",
    [LANG_KO] = "지금 미세 조정을 하시겠습니까?",
    [LANG_PL] = "Czy chcesz teraz dokonać drobnej regulacji?",
};

const char* str_425[NUM_LANGUAGES] = {
    [LANG_EN] = "Device no response for 5 seconds. Adjustment cancelled. Please try again.",
    [LANG_ZH] = "裝置 5 秒無回應，調整已取消，請重新嘗試。",
    [LANG_DE] = "Keine Antwort vom Gerät seit 5 Sekunden. Einstellung abgebrochen. Bitte erneut versuchen.",
    [LANG_FR] = "Appareil sans réponse pendant 5 secondes. Réglage annulé. Veuillez réessayer.",
    [LANG_ES] = "El dispositivo no respondió durante 5 segundos. Ajuste cancelado. Inténtelo de nuevo.",
    [LANG_IT] = "Nessuna risposta dal dispositivo per 5 secondi. Regolazione annullata. Riprova.",
    [LANG_NL] = "Het apparaat reageert 5 seconden niet. Aanpassing geannuleerd. Probeer het opnieuw.",
    [LANG_JA] = "デバイスが5秒間応答しなかったため、調整をキャンセルしました。再試行してください。",
    [LANG_KO] = "장치가 5초 동안 반응이 없습니다. 조정이 취소되었습니다. 다시 시도하십시오.",
    [LANG_PL] = "Urządzenie nie odpowiada przez 5 sekund. Drobna regulacja została anulowana. Proszę spróbować ponownie.",
};

const char* str_426[NUM_LANGUAGES] = {
    [LANG_EN] = "Right ▲/▼ to adjust. Right middle button to switch Gear/Offset.",
    [LANG_ZH] = "右側 ▲/▼ 按鈕進行調整，右側中鍵切換檔位/微調。",
    [LANG_DE] = "▲/▼ rechts: Justierung. Mitteltaste rechts: Gang/Justierung.",
    [LANG_FR] = "▲/▼ à droite: réglage Milieu droit: vitesse/réglage",
    [LANG_ES] = "▲/▼ derecha: ajuste Medio der.: marcha/ajuste",
    [LANG_IT] = "▲/▼ destro: regolazione Centro destro: marcia/regolazione",
    [LANG_NL] = "▲/▼ rechts: afstellen Midden rechts: versn./afstellen",
    [LANG_JA] = "右側▲/▼で微調整。右側の中央ボタンでギア/オフセットを切り替えます。",
    [LANG_KO] = "오른쪽 ▲/▼ 버튼으로 미세 조정. 오른쪽 중간 버튼으로 기어/미세 조정을 전환.",
    [LANG_PL] = "▲/▼ prawy: regulacja Środkowy prawy: bieg/regulacja",
};

const char* str_427[NUM_LANGUAGES] = {
    [LANG_EN] = "Offset",
    [LANG_ZH] = "微調",
    [LANG_DE] = "Feineinstellung",
    [LANG_FR] = "Réglage fin",
    [LANG_ES] = "Ajuste fino",
    [LANG_IT] = "Offset",
    [LANG_NL] = "Fijn afstelling",
    [LANG_JA] = "微調整",
    [LANG_KO] = "미세 조정",
    [LANG_PL] = "Korekta",
};

const char* str_428[NUM_LANGUAGES] = {
    [LANG_EN] = "◀/▶ to adjust. ▲/▼ to switch Gear/Offset.",
    [LANG_ZH] = "◀/▶ 按鈕進行調整，▲/▼ 按鈕切換檔位/微調 。",
    [LANG_DE] = "◀/▶ zur Feinabstimmung. ▲/▼ zum Wechseln von Gang/Feinabstimmung.",
    [LANG_FR] = "◀/▶ pour le réglage fin. ▲/▼ pour changer de vitesse/réglage fin.",
    [LANG_ES] = "◀/▶ para ajuste fino. ▲/▼ para cambiar marcha/ajuste fino.",
    [LANG_IT] = "◀/▶ per la regolazione fine. ▲/▼ per cambiare marcia/regolazione fine.",
    [LANG_NL] = "◀/▶ : afstellen ▲/▼ : versn./afstellen",
    [LANG_JA] = "◀/▶ で調整。▲/▼ でギア/オフセットを切り替え。",
    [LANG_KO] = "◀/▶ 버튼으로 미세 조정. ▲/▼ 버튼으로 기어/미세 조정을 전환.",
    [LANG_PL] = "◀/▶: regulacja ▲/▼: bieg/regulacja",
};

const char* str_429[NUM_LANGUAGES] = {
    [LANG_EN] = "Select a brightness mode that adjusts automatically or stays constant.",
    [LANG_ZH] = "選擇自動調整或保持固定的亮度模式",
    [LANG_DE] = "Wählen Sie einen Helligkeitsmodus, der sich automatisch anpasst oder konstant bleibt.",
    [LANG_FR] = "Sélectionnez un mode de luminosité qui s'ajuste automatiquement ou reste constant.",
    [LANG_ES] = "Seleccione un modo de brillo que se ajuste automáticamente o permanezca constante.",
    [LANG_IT] = "Seleziona una modalità di luminosità che si adatti automaticamente o rimanga costante.",
    [LANG_NL] = "Kies een helderheidsmodus die automatisch aanpast of constant blijft.",
    [LANG_JA] = "自動調整または固定輝度の明るさモードを選択してください。",
    [LANG_KO] = "자동으로 조절되거나 일정하게 유지되는 밝기 모드를 선택하십시오.",
    [LANG_PL] = "Wybierz tryb jasności, który dostosowuje się automatycznie lub pozostaje stały.",
};

const char* str_430[NUM_LANGUAGES] = {
    [LANG_EN] = "Then",
    [LANG_ZH] = "然後",
    [LANG_DE] = "Dann",
    [LANG_FR] = "Puis",
    [LANG_ES] = "Luego",
    [LANG_IT] = "Poi",
    [LANG_NL] = "Vervolgens",
    [LANG_JA] = "その後",
    [LANG_KO] = "그다음",
    [LANG_PL] = "Następnie",
};

const char* str_431[NUM_LANGUAGES] = {
    [LANG_EN] = "Navigation",
    [LANG_ZH] = "導航",
    [LANG_DE] = "Navigation",
    [LANG_FR] = "Navigation",
    [LANG_ES] = "Navegación",
    [LANG_IT] = "Navigazione",
    [LANG_NL] = "Navigatie",
    [LANG_JA] = "ナビゲーション",
    [LANG_KO] = "내비게이션",
    [LANG_PL] = "Nawigacja",
};

const char* str_432[NUM_LANGUAGES] = {
    [LANG_EN] = "Waiting for navigation...",
    [LANG_ZH] = "等待導航啟動中...",
    [LANG_DE] = "Navigation wird vorbereitet...",
    [LANG_FR] = "En attente du démarrage de la navigation...",
    [LANG_ES] = "Esperando que se inicie la navegación...",
    [LANG_IT] = "In attesa dell'avvio della navigazione...",
    [LANG_NL] = "Wachten tot navigatie start...",
    [LANG_JA] = "ナビゲーションの開始を待っています...",
    [LANG_KO] = "내비게이션 시작을 기다리는 중...",
    [LANG_PL] = "Oczekiwanie na nawigację...",
};

const char **str_arr[] = {
    str_001, str_002, str_003, str_004, str_005,
    str_018, str_019, str_020,

    str_026, str_027, str_028, str_029, str_030,
    str_031, str_032, str_033, str_034, str_035,
    str_036, str_037, str_038, str_039, str_040,
    str_041, str_042, str_043, str_044, str_045,
    str_046, str_047, str_048,

    str_057, str_058, str_059, str_060, str_061, str_062, str_063,
    str_064, str_065, str_066, str_067,
    str_068, str_069, str_070, str_071, str_072, str_073, str_074, str_075,

    str_076, str_077, str_078, str_079, str_080, str_081, str_082, str_083, str_084, str_085,
    str_086, str_087, str_088, str_089, str_090, str_091, str_092, str_093, str_094, str_095,
    str_096, str_097, str_098, str_099, str_100, str_101, str_102, str_103, str_104, str_105,
    str_106, str_107, str_108, str_109, str_110, str_111, str_112, 

    str_116, str_117, str_118, str_119, str_120,
    str_121, str_122, str_123, str_124, str_125,
    str_127, str_128, str_129, str_130, str_131,

    str_134, str_135, str_136,
    str_138,
    str_141,
    str_145, str_146, str_147, str_148,
    str_158,

    str_172, str_173, str_174, str_175, str_176, str_177,
    str_183,
    str_189,
    str_195,
    str_201,
    str_207,
    str_209,

    str_214, str_215,
    str_216, str_217,
    str_219, str_220,
    str_223,
    str_229,
    str_233, str_234, str_235,

    str_246, str_247,
    str_249,

    str_265,
    str_270,
    str_274, str_275, str_276,
    str_286, str_287,

    str_304, str_305, str_306, str_307,
    str_309, str_310, str_311,
    str_312, str_313, str_314, str_315, str_316,
    str_317, str_318, str_319, str_320, str_321,
    str_322, str_323, str_324, str_325, str_326,
    str_327, str_328,
    str_332, str_333,
    str_335, str_336, str_337,
    str_341, str_342,
    str_349, str_350,
    str_352,
    str_354, str_355, str_356, str_357, str_358, str_359, str_360,
    str_361, str_362, str_363, str_364, str_365,
    str_367, str_368, str_369,
    str_371,
    str_374, str_375, str_376,
    str_379, str_380,
    str_382, str_383, str_384, str_385,
    str_386, str_387, str_388, str_389, str_390,
    str_394,

    str_395, str_396, str_397, str_398, str_399, str_400, str_401, str_402, str_403, str_404, str_405,
    str_406, str_407, str_401, str_402, str_403, str_404, str_405, str_406, str_407, str_408, str_409,
    str_410, str_411, str_412, str_413, str_414, str_415, str_416, str_417, str_418, str_419, str_420,
    str_421, str_422, str_423, str_424, str_425, str_426, str_427, str_428, str_429, str_430, str_431,
    str_432,
};

const char **navigation_str_arr[] = {
    str_076, str_077, str_078, str_079, str_080, str_081, str_082, str_083, str_084, str_085,
    str_086, str_087, str_088, str_089, str_090, str_091, str_092, str_093, str_094, str_095,
    str_096, str_097, str_098, str_099, str_100, str_101, str_102, str_103, str_104, str_105,
    str_106, str_107, str_108, str_109, str_110, str_111, str_112,
};

#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof((arr)[0]))
// ======================== Language ==========================

const char* get_str_by_lang(char* string ,uint8_t lang){

    uint32_t arr_num = ARRAY_SIZE(str_arr);

    for (int i = 0; i < arr_num; i++) {
        if (strcmp(string, str_arr[i][LANG_EN]) == 0) {
            return str_arr[i][lang];
        }
    }
    return string;
}

const char* get_language_string(uint8_t lang) {

    if (lang < NUM_LANGUAGES) {
        return str_329[lang];
    } else {
        return "Unknown Language";
    }
}

const char* get_unit_string(uint8_t lang, uint8_t unit) {

    if (unit == 0) {          // 0 : Metric
        return str_019[lang];
    } else if (unit == 1) {   // 1 : Imperial
        return str_020[lang];
    } else {
        return "Unknown Unit";
    }

}

void gen_field_string(int value, uint8_t  lang, char* output, size_t output_size) {  // 1 field, 2 field ...

    const char* template = str_175[lang];

    snprintf(output, output_size, template, value);
}

const char* get_str_by_index(uint32_t index ,uint8_t lang){

    uint32_t arr_num = ARRAY_SIZE(str_arr);

    if (index < arr_num) {
        return str_arr[index][lang];
    }

    return NULL;
}

// ====== HMI2.0(sys_lang)  -> 0x646(d_lang) ============
uint8_t to_d_lang(uint8_t sys_lang){

    uint8_t ret_lang;

    switch (sys_lang) {

    case LANG_EN:
        ret_lang = 0x0;
        break;
    case LANG_ZH:
        ret_lang = 0x6;
        break;
    case LANG_DE:
        ret_lang = 0x2;
        break;
    case LANG_FR:
        ret_lang = 0x1;
        break;
    case LANG_ES:
        ret_lang = 0x4;
        break;
    case LANG_IT:
        ret_lang = 0x5;
        break;
    case LANG_NL:
        ret_lang = 0x3;
        break;
    case LANG_JA:
        ret_lang = 0x8;
        break;
    case LANG_KO:
        ret_lang = 0x9;
        break;
    case LANG_PL:
        ret_lang = 0xA;
        break;
    default:
        ret_lang = 0x0;
        break;
    }

    return ret_lang;
}

// ====== 0x646(d_lang) -> HMI2.0(sys_lang) ============
uint8_t to_sys_lang(uint8_t d_lang){

    uint8_t ret_lang;

    switch (d_lang) {
    case 0x0:
        ret_lang = LANG_EN;
        break;
    case 0x1:
        ret_lang = LANG_FR;
        break;
    case 0x2:
        ret_lang = LANG_DE;
        break;
    case 0x3:
        ret_lang = LANG_NL;
        break;
    case 0x4:
        ret_lang = LANG_ES;
        break;
    case 0x5:
        ret_lang = LANG_IT;
        break;
    case 0x6:
    case 0x7:
        ret_lang = LANG_ZH;
        break;
    case 0x8:
        ret_lang = LANG_JA;
        break;
    case 0x9:
        ret_lang = LANG_KO;
        break;
    case 0xA:
        ret_lang = LANG_PL;
        break;
    default:
        ret_lang = LANG_EN;
        break;
    }

    return ret_lang;
}

const char** get_navigation_strings(uint16_t index) {

    return navigation_str_arr[index];
}
