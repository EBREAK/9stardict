#include <u.h>
#include <libc.h>
#include <bio.h>

unsigned long
ntohl(int x)
{
	unsigned long n;
	unsigned char *p;

	n = x;
	p = (unsigned char*)&n;
	return (p[0]<<24)|(p[1]<<16)|(p[2]<<8)|p[3];
}

 #define MIN(a, b)	((a) < (b)? (a): (b))

void main(int argc, char *argv[]) {
	if (argc < 2) {
		fprint(2, "usage: %s word\n", argv[0]);
		exits("no arg");
	}

	char *idx_fn = nil;
	char *dict_fn = nil;
	idx_fn = getenv("stardict_idx");
	dict_fn = getenv("stardict_dict");

	if ((idx_fn == nil) || (dict_fn == nil)) {
		sysfatal("no dict file");
	}

	Biobuf *idx_bio = nil;
	Biobuf *dict_bio = nil;

	idx_bio = Bopen(idx_fn, OREAD);
	dict_bio = Bopen(dict_fn, OREAD);

	if ((idx_bio == nil) || (dict_bio == nil)) {
		sysfatal("open dict file fail");
	}

	char *word;
	word = argv[1];

	u32int idx_size = 0;
	idx_size = Bseek(idx_bio, 0, 2);
	Bseek(idx_bio, 0, 0);

	u32int readed = 0;
	char *stmp;
	u32int word_offset;
	u32int word_size;
	long ret;
	char buf[32];
	while(readed < idx_size) {
		stmp = Brdstr(idx_bio, 0x0, 0x0);
		if (stmp == nil) {
			sysfatal("idx file eof\n");
		}
		readed += strlen(stmp) + 1;
		ret = Bread(idx_bio, &word_offset, 4);
		readed += ret;
		ret = Bread(idx_bio, &word_size, 4);
		readed += ret;
		if (cistrcmp(stmp, word) == 0) {
			word_offset = ntohl(word_offset);
			word_size = ntohl(word_size);
			Bseek(dict_bio, word_offset, 0);
			readed = 0;
			while(readed < word_size) {
				ret = Bread(dict_bio, buf, MIN(word_size - readed, sizeof(buf)));
				write(1, buf, ret);
				readed += ret;
			}
			exits(nil);
		}
		free(stmp);
	}
	
	print("word %s not found\n", word);

	exits(nil);
}