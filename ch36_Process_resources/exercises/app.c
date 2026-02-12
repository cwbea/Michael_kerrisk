
	if (setrlimit(RLIMIT_CPU, &rl) == -1)
	{
		perror("setrlimit failed");
		exit(EXIT_FAILURE);
	}

	printf("New soft CPU limit set to %ld seconds\n", rl.rlim_cur); 

	if (getrlimit(RLIMIT_CPU, &rl) == -1)
	{
		perror("getrlimit failed");
		exit(EXIT_FAILURE);
	}

	printf("Current CPU limits -> soft: %ld sec, Hard: %ld sec\n",
			rl.rlim_cur, rl.rlim_max);

	

