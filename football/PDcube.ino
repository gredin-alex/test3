void PDcube(int err){
  int u, err_old;
  u = KP * err + KD * (err - err_old) + KC * (err * err * err); //Вычисляем управл.возд.
  err_old = err;
}