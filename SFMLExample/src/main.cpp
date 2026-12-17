#include "View.h"
#include <ctime>
#include <cstdlib>

int main()
{
	std::srand(static_cast<unsigned>(std::time(nullptr)));
	View view;

	view.run();



	return 0;

}

