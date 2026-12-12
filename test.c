		printf("###############STACK B\n");
		current = ps->b.top;
		while (current)
		{
			printf("%d, ", current->value);
			current = current->next;
		}
		printf("\n");
		current = ps->a.top;
		printf("###############STACK A\n");
		while (current)
		{
			printf("%d, ", current->value);
			current = current->next;
		}
		printf("\n");


		?????
