#ifndef FEED_H
#define FEED_H

#include <stdio.h>
#include <stdlib.h>
#include "../boolean.h"
#include "../post/post.h"
#include "../waktu/waktu.h"
#include "../social/social.h"
#include "../mesin_kata/mesinkata.h"

typedef Post* ElTypeFeed;

typedef struct{
    ElTypeFeed *T;
    int Neff;
    int MaxEl;
} Feed;


void FeedCreate(Feed *H, int maxEl);

void FeedFree(Feed *H);

void FeedClear(Feed *H);


boolean IsFeedEmpty(Feed H);
boolean IsFeedFull(Feed H);

void InsertFeed(Feed *H, ElTypeFeed p);

ElTypeFeed FeedPopMax(Feed *H);

ElTypeFeed FeedPeekMax(Feed H);

void ShowFeed(const char *mode, int limit, User *currentUser, Post *posts, int postCount, Social *socials, int socialCount);

#endif
