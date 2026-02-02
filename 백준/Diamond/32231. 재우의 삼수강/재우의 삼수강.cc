#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

/**
 * 수영장 최소 시간 계산 함수
 * 속력 v = y 이므로, 이동 시간 dt = ds / y 입니다.
 * 이는 쌍곡 기하학의 푸앵카레 반평면 모델에서의 거리 공식과 일치합니다.
 */
void solve() {
    long long x1, y1, x2, y2;
    if (!(cin >> x1 >> y1 >> x2 >> y2)) return;

    // 두 점 사이의 유클리드 거리의 제곱 (dx^2 + dy^2)
    long double dx = (long double)(x1 - x2);
    long double dy = (long double)(y1 - y2);
    long double dist_sq = dx * dx + dy * dy;

    // 쌍곡 거리 공식의 인자 계산: 1 + (dist_sq / (2 * y1 * y2))
    long double argument = 1.0 + (dist_sq / (2.0 * y1 * y2));

    // acosh 함수를 사용하여 최소 시간 계산
    // acosh(x)는 x >= 1에서 정의되며, 두 점이 같을 때 0을 반환합니다.
    long double min_time = acosh(argument);

    // 정밀도를 높여 출력 (소수점 10자리)
    cout << fixed << setprecision(6) << min_time << "\n";
}

int main() {
    // 입출력 성능 최적화
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int T;
    if (!(cin >> T)) return 0;

    while (T--) {
        solve();
    }

    return 0;
}