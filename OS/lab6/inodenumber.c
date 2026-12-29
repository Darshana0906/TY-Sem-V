#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <ext2fs/ext2_fs.h>

int main(int argc, char *argv[])
{
    int fd = open(argv[1], O_RDONLY);
    int ino = atoi(argv[2]);

    struct ext2_super_block sb;
    struct ext2_group_desc gd;
    struct ext2_inode inode;

    //superblock - at offset 1024 bytes
    lseek(fd, 1024, SEEK_SET);
    read(fd, &sb, sizeof(sb));

    int block_size = 1024 << sb.s_log_block_size;

    
    int group = (ino - 1) / sb.s_inodes_per_group;
    int index = (ino - 1) % sb.s_inodes_per_group;

    
    lseek(fd, block_size + group * sizeof(gd), SEEK_SET);
    read(fd, &gd, sizeof(gd));

    off_t offset =
        (off_t)gd.bg_inode_table * block_size +
        (off_t)index * sb.s_inode_size;

    lseek(fd, offset, SEEK_SET);
    read(fd, &inode, sizeof(inode));

    printf("Inode %d : \n", ino);
    printf("Mode: %o\n", inode.i_mode);
    printf("UID: %u\n", inode.i_uid);
    printf("GID: %u\n", inode.i_gid);
    printf("Size: %u\n", inode.i_size);
    printf("Links: %u\n", inode.i_links_count);
    printf("Blocks: %u\n", inode.i_blocks);
    close(fd);
}