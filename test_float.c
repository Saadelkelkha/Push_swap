int main()
{
	double disorder = 49.295;
    int    integer_part;
    int    decimal_part;

    integer_part = (int)disorder;// 10.01
    decimal_part = (disorder * 100) - (integer_part * 100) + 0.5;
	if(integer_part < 10)
		printf("0");
	printf("%d.", integer_part);
	if(decimal_part < 10)
		printf("0");
	printf("%d", decimal_part);
}
