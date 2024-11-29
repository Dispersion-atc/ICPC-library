double stop_watch(struct timespec start_time) {
  // 経過時間を秒単位で返す.
  struct timespec end_time;
  clock_gettime(CLOCK_REALTIME, &end_time);
  long long int sec = end_time.tv_sec - start_time.tv_sec;
  long long int nsec = end_time.tv_nsec - start_time.tv_nsec;
  return (double)sec + (double)nsec / (1000 * 1000 * 1000);
}

/*
初期化
  struct timespec start_time;
  clock_gettime(CLOCK_REALTIME, &start_time);

時間取得
stop_watch(start_time);

// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
*/

double randdouble(double l, double r) {
  // l以上r以下の実数を返す.
  return l + (r - l) * (double)rand() / RAND_MAX;
}

int randint(int l, int r) {
  // l以上r以下の整数を返す.
  return l + rand() % (r - l + 1);
}

mt19937_64 rng(2024); // [0, 2^64)
ll randint(ll l, ll r) { return l + rng() % (r - l + 1); }

// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

double SA_start, SA_end;
double T0;
double T1;
double get_temp(double Time) {
  return T0 + (Time - SA_start) * (T0 - T1) / (SA_start - SA_end);
}

// 焼きなましの更新
/*
// diff は大きいが嬉しい
if(diff>-10*temp&&randdouble(0,1)<exp(min(0.0,diff/temp))){
  // 解を更新
}
else{
  // 解は更新しない
}
*/