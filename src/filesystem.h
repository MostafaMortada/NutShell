/* filesystem.h */

#ifndef FILESYSTEM_H
#define FILESYSTEM_H

#define FS_APPVAR ("NutShlFS")

struct fs_dir_t {
	int id;
	char *name;

};

struct fs_item_t {

};

int fs_init();
void fs_printdbgtree();
int fs_getoffset(char *path);
int fs_mkdir();
int fs_rmdir();
int fs_remove(char *path);

#endif
