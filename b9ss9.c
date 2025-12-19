#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <locale.h>
#ifdef _WIN32
#include <windows.h>
#endif

#define TOTAL_QUESTIONS 10
#define NUM_RANDOM_QUESTIONS 5
#define MAX_NAME_LEN 50
#define LEADERBOARD_FILE "leaderboard.txt"

// Cấu trúc lưu trữ câu hỏi trắc nghiệm
typedef struct {
    char question[256];
    char options[4][100];
    char answer; // 'A', 'B', 'C', 'D'
} QuizQuestion;

// Cấu trúc lưu trữ bảng xếp hạng
typedef struct {
    char name[MAX_NAME_LEN];
    int score;
} LeaderboardEntry;

// Danh sách câu hỏi (AI-generated prompt: "Viết 10 câu hỏi trắc nghiệm C cơ bản, 4 lựa chọn, chỉ rõ đáp án đúng.")
QuizQuestion questions[TOTAL_QUESTIONS] = {
    {"Hàm nào dùng để in ra màn hình?", {"A. scanf", "B. printf", "C. gets", "D. puts"}, 'B'},
    {"Kết quả của 5+3*2 là gì?", {"A. 16", "B. 21", "C. 11", "D. 8"}, 'C'},
    {"Kiểu dữ liệu nào lưu số thực?", {"A. int", "B. float", "C. char", "D. short"}, 'B'},
    {"Ký tự kết thúc chuỗi trong C là?", {"A. '\\n'", "B. '\\0'", "C. '\\t'", "D. ' ' "}, 'B'},
    {"Câu lệnh lặp nào có thể dùng trong C?", {"A. for", "B. repeat", "C. foreach", "D. until"}, 'A'},
    {"Thư viện nào cho hàm rand()?", {"A. stdio.h", "B. string.h", "C. stdlib.h", "D. math.h"}, 'C'},
    {"Hàm nào đọc 1 chuỗi ký tự từ bàn phím?", {"A. scanf", "B. gets", "C. getline", "D. printf"}, 'B'},
    {"Giá trị của biểu thức (7/2) trong C là?", {"A. 3", "B. 3.5", "C. 4", "D. 2.5"}, 'C'},
    {"Cú pháp comment 1 dòng trong C?", {"A. //", "B. <!-- -->", "C. #", "D. --"}, 'A'},
    {"Lệnh nào khai báo biến nguyên?", {"A. int a", "B. var a", "C. let a", "D. integer a"}, 'A'}
};

// Giải thích ngắn cho từng câu (cùng chỉ số với questions)
const char *explanations[TOTAL_QUESTIONS] = {
    "printf là hàm in ra màn hình, scanf là nhập, gets/puts khác chức năng.",
    "Thứ tự ưu tiên * trước +, 3*2=6, 5+6=11 nên đáp án C.",
    "float lưu số thực; int/char/short không phải kiểu số thực.",
    "Chuỗi trong C kết thúc bởi ký tự '\\0' (null terminator).",
    "C trong C hỗ trợ for/while/do-while; repeat/foreach/until không có.",
    "rand() nằm trong stdlib.h (không phải stdio.h, string.h, math.h).",
    "gets/scanf có thể đọc, nhưng gets nguy hiểm; đáp án cho đọc chuỗi là gets.",
    "(7/2) với toán tử / giữa hai int cho ra 3 (lấy phần nguyên).",
    "// là comment một dòng trong C; các lựa chọn khác thuộc ngôn ngữ khác.",
    "Khai báo biến nguyên dùng 'int a'; var/let/integer không thuộc chuẩn C."
};

// AI prompt: "Viết hàm trộn mảng theo thứ tự ngẫu nhiên (Fisher-Yates shuffle)"
void shuffle(int *array, int n) {
    for (int i = n-1; i > 0; i--) {
        int j = rand() % (i+1);
        int tmp = array[i];
        array[i] = array[j];
        array[j] = tmp;
    }
}

// Hàm nhập đáp án, kiểm tra hợp lệ (AI prompt: "Viết hàm nhập đáp án (A–D) với kiểm tra lỗi.")
char input_answer() {
    char ans[10];
    while (1) {
        printf("Nhập đáp án của bạn (A, B, C, D): ");
        if (fgets(ans, sizeof(ans), stdin)) {
            if (ans[0] >= 'a' && ans[0] <= 'd') return ans[0] - 32;
            if (ans[0] >= 'A' && ans[0] <= 'D') return ans[0];
        }
        printf("Đáp án không hợp lệ. Vui lòng nhập lại!\n");
    }
}

// AI prompt: "Hàm lưu leaderboard vào file (Ghi tên và điểm, nối thêm dòng mới)."
void save_leaderboard(const char *name, int score) {
    FILE *fp = fopen(LEADERBOARD_FILE, "a");
    if (fp) {
        fprintf(fp, "%s %d\n", name, score);
        fclose(fp);
    }
}

// AI prompt: "Đọc bảng xếp hạng từ file, sắp xếp giảm dần theo điểm, hiển thị ra màn hình."
void display_leaderboard() {
    LeaderboardEntry entries[100];
    int count = 0;
    FILE *fp = fopen(LEADERBOARD_FILE, "r");
    if (fp) {
        while (fscanf(fp, "%s %d", entries[count].name, &entries[count].score) == 2) {
            count++;
        }
        fclose(fp);

        // Sắp xếp điểm giảm dần
        for (int i = 0; i < count-1; ++i)
            for (int j = i+1; j < count; ++j)
                if (entries[j].score > entries[i].score) {
                    LeaderboardEntry tmp = entries[i];
                    entries[i] = entries[j];
                    entries[j] = tmp;
                }

        // In bảng đẹp (có STT, tên rộng 24, điểm rộng 6)
        printf("\n╔════╦═════════════════════════╦════════╗\n");
        printf("║ %-2s ║ %-23s ║ %-6s ║\n", "Stt", "Tên", "Điểm");
        printf("╠════╬═════════════════════════╬════════╣\n");
        for (int i=0; i<count; ++i) {
            printf("║ %-2d ║ %-23.23s ║ %-6d ║\n", i+1, entries[i].name, entries[i].score);
        }
        printf("╚════╩═════════════════════════╩════════╝\n");
    } else {
        printf("Chưa có bảng xếp hạng.\n");
    }
}

// AI prompt: "Hàm chơi Quiz Game: hỏi tên, random 5 câu hỏi, nhập đáp án, tính điểm, lưu điểm, hiển thị leaderboard."
void play_quiz() {
    char player_name[MAX_NAME_LEN];
    // Nhập tên, kiểm tra không rỗng
    while (1) {
        printf("Nhập tên của bạn: ");
        if (!fgets(player_name, sizeof(player_name), stdin)) {
            continue;
        }
        // Xóa ký tự '\n' nếu có
        player_name[strcspn(player_name, "\n")] = 0;
        // Bỏ khoảng trắng đầu/cuối
        int len = (int)strlen(player_name);
        while (len > 0 && (player_name[len-1] == ' ' || player_name[len-1] == '\t')) {
            player_name[--len] = '\0';
        }
        int start = 0;
        while (player_name[start] == ' ' || player_name[start] == '\t') start++;
        if (start > 0) {
            memmove(player_name, player_name + start, len - start + 1);
            len -= start;
        }
        if (len > 0) break;
        printf("Tên không được để trống, vui lòng nhập lại!\n");
    }

    int indices[TOTAL_QUESTIONS];
    for (int i = 0; i < TOTAL_QUESTIONS; ++i)
        indices[i] = i;
    shuffle(indices, TOTAL_QUESTIONS);

    int score = 0;

    for (int i = 0; i < NUM_RANDOM_QUESTIONS; ++i) {
        int idx = indices[i];
        printf("\nCâu %d: %s\n", i+1, questions[idx].question);
        for (int opt = 0; opt < 4; ++opt) {
            printf("%s\n", questions[idx].options[opt]);
        }
        char ans = input_answer();
        if (ans == questions[idx].answer) {
            printf("Đúng!\n");
            score++;
        } else {
            printf("Sai! Đáp án đúng là %c.\n", questions[idx].answer);
        }
        // Luôn in giải thích ngắn sau mỗi câu
        printf("Giải thích: %s\n", explanations[idx]);
    }
    printf("\nHoàn thành. Điểm của bạn: %d/%d\n", score, NUM_RANDOM_QUESTIONS);

    save_leaderboard(player_name, score);

    display_leaderboard();
}

// AI prompt: "Viết hướng dẫn các prompt đã dùng khi làm chương trình, hỏi AI, đánh giá sử dụng AI."
void print_ai_prompts() {
    printf("\n===== Ứng dụng AI và các prompt đã dùng =====\n");
    printf("1. Prompt cơ bản: Sinh code khởi tạo chương trình Quiz Game đơn giản.\n");
    printf("2. Prompt nâng cao:\n   - Random câu hỏi: Viết hàm trộn mảng theo thứ tự ngẫu nhiên (Fisher-Yates shuffle).\n");
    printf("   - Lưu/xuất điểm: Viết hàm lưu leaderboard vào file (Ghi tên và điểm, nối thêm dòng mới).\n");
    printf("   - Đọc/sắp xếp file: Đọc bảng xếp hạng từ file, sắp xếp giảm dần theo điểm.\n");
    printf("3. Nhờ AI giải thích: Hỏi AI về hàm rand(), struct, fopen().\n");
    printf("4. Refactor/tối ưu: Nhờ AI viết lại code gọn, tách hàm, thêm comment mô tả.\n");
    printf("5. Fixbug: Khi code lỗi, copy log hỏi AI.\n");
    printf("6. Đánh giá AI: Hỏi AI về ưu nhược điểm khi dùng AI cho chương trình này.\n");

    printf("\n=== Ưu điểm dùng AI viết code này ===\n");
    printf("- Tiết kiệm thời gian tạo/kiểm thử chức năng cơ bản.\n");
    printf("- Học được các mẫu code khoẻ, cách tổ chức hàm, chia nhỏ code, giải thích và tài liệu rõ ràng.\n");
    printf("- Sửa lỗi, refactor rất nhanh, dễ mở rộng (thêm chức năng mới nhờ prompt).\n");

    printf("\n=== Nhược điểm ===\n");
    printf("- Đôi khi AI sinh code còn lỗi, cần biết kiểm tra logic/chỉnh lại.\n");
    printf("- Nếu giao toàn bộ cho AI, dễ phụ thuộc, có thể bỏ sót chi tiết, comment kém chính xác.\n");
    printf("- Code máy móc, thiếu sáng tạo cá nhân nếu chỉ copy.\n");

    printf("\n=== Nhận xét cá nhân ===\n");
    printf("AI hỗ trợ cực tốt cho phần sinh code mẫu, kiểm tra, cũng như học hỏi các giải pháp ngắn gọn. Tuy nhiên, nên tự kiểm tra và đọc hiểu, bổ sung ý tưởng sáng tạo riêng cho sản phẩm mình.\n");
}

// Menu bắt đầu chơi
int read_menu_choice() {
    char buf[16];
    printf("\n╔══════════════════════╗\n");
    printf("║      MENU CHÍNH      ║\n");
    printf("╠══════════════════════╣\n");
    printf("║ 1. Chơi quiz         ║\n");
    printf("║ 2. Xem bảng xếp hạng ║\n");
    printf("║ 3. Xem hướng dẫn AI  ║\n");
    printf("║ 0. Thoát             ║\n");
    printf("╚══════════════════════╝\n");
    printf("Chọn: ");
    if (!fgets(buf, sizeof(buf), stdin)) return -1;
    return atoi(buf);
}

int main() {
    // Thiết lập hiển thị UTF-8 cho Windows console để không lỗi dấu tiếng Việt
    setlocale(LC_ALL, ".UTF-8");
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    system("chcp 65001 > NUL");
#endif

    srand(time(NULL)); // Tạo seed cho rand (AI giải thích: Lấy giờ hệ thống làm seed để random)
    printf("==== QUIZ GAME IN C ====\n");

    while (1) {
        int choice = read_menu_choice();
        switch (choice) {
            case 1:
                play_quiz();
                break;
            case 2:
                display_leaderboard();
                break;
            case 3:
                print_ai_prompts();
                break;
            case 0:
                printf("Tạm biệt!\n");
                return 0;
            default:
                printf("Lựa chọn không hợp lệ, vui lòng chọn lại.\n");
        }
    }

    return 0;
}
