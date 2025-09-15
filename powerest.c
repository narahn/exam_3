#include <stdio.h>
#include <stdlib.h>

void	subset(int target, int numbers, int *res, int *nums, int index, int size, int sum)
{
	if (index == numbers)
	{
		if (sum == target)
		{
			int i = 0;
			while (i < size)
			{
				printf("%d", res[i]);
				if (i < size - 1)
					printf(" ");
				i++;
			}
			printf("\n");
		}
		return ;
	}
	subset(target, numbers, res, nums, index + 1, size, sum);
	res[size] = nums[index];
	subset(target, numbers, res, nums, index + 1, size + 1, sum + nums[index]);
}

int main(int ac, char **av)
{
	if (ac < 2)
		return 1;
	int target = atoi(av[1]);
	int numbers = ac - 2;
	int *nums = malloc(numbers * sizeof(int));
	int *res = malloc(numbers * sizeof(int));

	if (!nums || !res)
		return 1;
	int i = 0;
	while (i < numbers)
	{
		nums[i] = atoi(av[i + 2]);
		i++;
	}
	subset(target, numbers, res, nums, 0, 0, 0);
	free(nums);
	free(res);
	return 0;
}
