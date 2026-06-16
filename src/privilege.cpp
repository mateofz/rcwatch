#include <string>
#include <unistd.h>
#include <pwd.h>

#include "includes/privilege.hpp"

void privilege_drop (std::string username)
{
	struct passwd *pw = getpwnam(username.c_str());
	if (!pw)
		{
		    perror("getpwnam");
		    exit(1);
		}
		
		if (setgid(pw->pw_gid) != 0)
		{
		perror("setgid");
		exit(1);
		}

		if (setuid(pw->pw_uid) != 0)
		{
		    perror("setuid");
		    exit(1);
		}
}
