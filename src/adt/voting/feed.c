#include "feed.h"

static boolean IsLater(ElTypeFeed p1, ElTypeFeed p2) {
    if (p1 == NULL || p2 == NULL) {
        return false;
    }

    return CompareWaktu(p1->created_at, p2->created_at) > 0;
}

static void SwapEl(ElTypeFeed *a, ElTypeFeed *b) {
    ElTypeFeed temp = *a;
    *a = *b;
    *b = temp;
}

static void PercolateUp(Feed *H, int i) {
    int parent = i / 2;
    while (i > 1 && IsLater(H->T[i], H->T[parent])) {
        SwapEl(&H->T[i], &H->T[parent]);
        i = parent;
        parent = i / 2;
    }
}

static void PercolateDown(Feed *H, int i) {
    int left, right, largest;

    while (1) {
        left = 2 * i;
        right = 2 * i + 1;
        largest = i;

        if (left <= H->Neff && IsLater(H->T[left], H->T[largest])) {
            largest = left;
        }
        if (right <= H->Neff && IsLater(H->T[right], H->T[largest])) {
            largest = right;
        }

        if (largest != i) {
            SwapEl(&H->T[i], &H->T[largest]);
            i = largest;
        } else {
            break;
        }
    }
}

void FeedCreate(Feed *H, int maxEl) {
    H->T = (ElTypeFeed *) malloc((maxEl + 1) * sizeof(ElTypeFeed));
    if (H->T == NULL) {
        H->Neff   = 0;
        H->MaxEl  = 0;
    } else {
        H->Neff   = 0;
        H->MaxEl  = maxEl;
    }
}

void FeedFree(Feed *H) {
    if (H->T != NULL) {
        free(H->T);
    }
    H->T    = NULL;
    H->Neff = 0;
    H->MaxEl = 0;
}

void FeedClear(Feed *H) {
    H->Neff = 0;
}

boolean IsFeedEmpty(Feed H) {
    return (H.Neff == 0);
}

boolean IsFeedFull(Feed H) {
    return (H.Neff == H.MaxEl);
}

void InsertFeed(Feed *H, ElTypeFeed p) {
    if (IsFeedFull(*H) || H->T == NULL) {
        return;
    }

    H->Neff++;
    H->T[H->Neff] = p;
    PercolateUp(H, H->Neff);
}

ElTypeFeed FeedPopMax(Feed *H) {
    if (IsFeedEmpty(*H) || H->T == NULL) {
        return NULL;
    }

    ElTypeFeed maxEl = H->T[1];

    H->T[1] = H->T[H->Neff];
    H->Neff--;

    if (!IsFeedEmpty(*H)) {
        PercolateDown(H, 1);
    }

    return maxEl;
}

ElTypeFeed FeedPeekMax(Feed H) {
    if (IsFeedEmpty(H) || H.T == NULL) {
        return NULL;
    }
    return H.T[1];
}

static boolean IsFollowing(User *currentUser, const char *target_user_id, Social *socials, int socialCount) {
    int i;
    for (i = 0; i < socialCount; i++) {
        if (isStrEqual(socials[i].follower_id, currentUser->user_id) &&
            isStrEqual(socials[i].following_id, target_user_id)) {
            return true;
        }
    }
    return false;
}

static void PrintFeedPost(Post *p, int nomor) {
    char waktuBuf[32];
    WaktuToString(p->created_at, waktuBuf);

    printf("%d. [%s] %s (%s) - oleh %s\n", nomor, p->post_id, p->title, waktuBuf, p->author_id);
}

void ShowFeed(const char *mode, int limit, User *currentUser, Post *posts, int postCount, Social *socials, int socialCount) {
    if (currentUser == NULL) {
        printf("Anda harus login terlebih dahulu untuk melihat feed.\n");
        return;
    }

    if (limit <= 0) {
        printf("Limit jumlah post harus > 0.\n");
        return;
    }

    Feed H;
    FeedCreate(&H, postCount);

    int i;
    for (i = 0; i < postCount; i++) {
        Post *p = &posts[i];

        if (IsFollowing(currentUser, p->author_id, socials, socialCount)) {
            InsertFeed(&H, p);
        }
    }

    if (IsFeedEmpty(H)) {
        printf("==========================\n");
        printf("Feed: %s (sorted by %s)\n", currentUser->username, mode);
        printf("==========================\n");
        printf("Feed kosong. Kamu belum mengikuti siapa pun atau belum ada post.\n");
        printf("==========================\n");
        FeedFree(&H);
        return;
    }

    printf("==========================\n");
    printf("Feed: %s (sorted by %s)\n", currentUser->username, mode);
    printf("==========================\n");

    if (isStrEqual((char *)mode, "LATEST")) {
        int count = 0;
        while (!IsFeedEmpty(H) && count < limit) {
            Post *p = FeedPopMax(&H);
            count++;
            PrintFeedPost(p, count);
        }
    }
    else if (isStrEqual((char *)mode, "NEWEST")) {
        int count = 0;

        int maxTake = limit;
        if (maxTake > H.Neff) {
            maxTake = H.Neff;
        }

        Post *buffer[maxTake];

        while (!IsFeedEmpty(H) && count < maxTake) {
            buffer[count] = FeedPopMax(&H);
            count++;
        }

        int idx;
        int nomor = 1;
        for (idx = count - 1; idx >= 0; idx--) {
            PrintFeedPost(buffer[idx], nomor);
            nomor++;
        }
    }
    else {
        printf("Mode %s tidak dikenali! Gunakan LATEST atau NEWEST.\n", mode);
    }

    printf("==========================\n");

    FeedFree(&H);
}