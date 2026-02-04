double PDcube(float err){
  double u = 0;        //Переменная управляющего воздействия

  u = KP * err + KD * (err - err_old) + KC * (err * err * err); //Вычисляем управл.возд.
  err_old = err;

  return u;
}