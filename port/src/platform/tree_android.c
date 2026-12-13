/* The document provider of hostfs_tree.c on Android: the Storage Access
 * Framework through the static methods of org.inspace.port.Drives, called
 * through JNI from the game's thread with the activity as their Context. */
#include "platform/hostfs_backend.h"

#include <SDL3/SDL.h>
#include <jni.h>
#include <stdlib.h>
#include <string.h>

static jclass drives;               /* a global reference */
static jmethodID root_id, children, open_doc;

/* Clears a Java exception the last call threw: 1 if there was one. */
static int failed(JNIEnv *env)
{
    if (!(*env)->ExceptionCheck(env))
        return 0;
    (*env)->ExceptionDescribe(env);
    (*env)->ExceptionClear(env);
    return 1;
}

/* Drives, from the app's class loader (the game's thread has the
 * system's). */
static int find_drives(JNIEnv *env, jobject activity)
{
    static const struct {
        jmethodID *id;
        const char *name, *signature;
    } methods[] = {
        {&root_id, "rootId", "(Ljava/lang/String;)Ljava/lang/String;"},
        {&children, "children", "(Landroid/content/Context;Ljava/lang/String;Ljava/lang/String;)[Ljava/lang/Object;"},
        {&open_doc, "open", "(Landroid/content/Context;Ljava/lang/String;Ljava/lang/String;)I"},
    };
    jclass activity_class = (*env)->GetObjectClass(env, activity);
    jmethodID get_loader = (*env)->GetMethodID(env, activity_class, "getClassLoader", "()Ljava/lang/ClassLoader;");
    jobject loader = get_loader ? (*env)->CallObjectMethod(env, activity, get_loader) : NULL;
    jclass loader_class = loader ? (*env)->GetObjectClass(env, loader) : NULL;
    jmethodID load = loader_class ? (*env)->GetMethodID(env, loader_class, "loadClass",
                                                        "(Ljava/lang/String;)Ljava/lang/Class;") : NULL;
    jstring name = load ? (*env)->NewStringUTF(env, "org.inspace.port.Drives") : NULL;
    jclass cls = name ? (*env)->CallObjectMethod(env, loader, load, name) : NULL;
    size_t i;

    if (failed(env) || !cls)
        return 0;
    for (i = 0; i < sizeof methods / sizeof methods[0]; i++)
        if (!(*methods[i].id = (*env)->GetStaticMethodID(env, cls, methods[i].name, methods[i].signature))) {
            failed(env);
            return 0;
        }
    drives = (*env)->NewGlobalRef(env, cls);
    return drives != NULL;
}

/* The thread's JNI environment in a new local frame, with the activity;
 * NULL if Drives cannot be called.  end() pops the frame. */
static JNIEnv *begin(jobject *activity)
{
    JNIEnv *env = SDL_GetAndroidJNIEnv();

    if (!env || (*env)->PushLocalFrame(env, 64) < 0)
        return NULL;
    *activity = SDL_GetAndroidActivity();
    if (*activity && (drives || find_drives(env, *activity)))
        return env;
    failed(env);
    (*env)->PopLocalFrame(env, NULL);
    return NULL;
}

static void end(JNIEnv *env)
{
    failed(env);
    (*env)->PopLocalFrame(env, NULL);
}

char *tree_root_id(const char *tree)
{
    jobject activity;
    JNIEnv *env = begin(&activity);
    jstring r;
    const char *s;
    char *out = NULL;

    if (!env)
        return NULL;
    r = (*env)->CallStaticObjectMethod(env, drives, root_id, (*env)->NewStringUTF(env, tree));
    if (!failed(env) && r && (s = (*env)->GetStringUTFChars(env, r, NULL))) {
        if ((out = malloc(strlen(s) + 1)))
            strcpy(out, s);
        (*env)->ReleaseStringUTFChars(env, r, s);
    }
    end(env);
    return out;
}

/* Drives.children gives {ids, names, sizes (-1: a folder), modified
 * (seconds)}. */
int tree_children(const char *tree, const char *id, TreeChildFn fn, void *user)
{
    jobject activity;
    JNIEnv *env = begin(&activity);
    jobjectArray r, ids, names;
    jlongArray sizes, times;
    jlong *size, *time;
    jsize n, i;

    if (!env)
        return 0;
    r = (*env)->CallStaticObjectMethod(env, drives, children, activity, (*env)->NewStringUTF(env, tree),
                                       (*env)->NewStringUTF(env, id));
    if (failed(env) || !r) {
        end(env);
        return 0;
    }
    ids = (*env)->GetObjectArrayElement(env, r, 0);
    names = (*env)->GetObjectArrayElement(env, r, 1);
    sizes = (*env)->GetObjectArrayElement(env, r, 2);
    times = (*env)->GetObjectArrayElement(env, r, 3);
    n = (*env)->GetArrayLength(env, ids);
    size = (*env)->GetLongArrayElements(env, sizes, NULL);
    time = (*env)->GetLongArrayElements(env, times, NULL);
    for (i = 0; size && time && i < n; i++) {
        jstring jid = (*env)->GetObjectArrayElement(env, ids, i);
        jstring jname = (*env)->GetObjectArrayElement(env, names, i);
        const char *cid = (*env)->GetStringUTFChars(env, jid, NULL);
        const char *cname = (*env)->GetStringUTFChars(env, jname, NULL);
        if (cid && cname)
            fn(cid, cname, size[i] < 0, size[i] < 0 ? 0 : (uint64_t)size[i], time[i], user);
        if (cid)
            (*env)->ReleaseStringUTFChars(env, jid, cid);
        if (cname)
            (*env)->ReleaseStringUTFChars(env, jname, cname);
        (*env)->DeleteLocalRef(env, jid);
        (*env)->DeleteLocalRef(env, jname);
    }
    if (size)
        (*env)->ReleaseLongArrayElements(env, sizes, size, JNI_ABORT);
    if (time)
        (*env)->ReleaseLongArrayElements(env, times, time, JNI_ABORT);
    end(env);
    return size && time;
}

int tree_open(const char *tree, const char *id)
{
    jobject activity;
    JNIEnv *env = begin(&activity);
    jint fd;

    if (!env)
        return -1;
    fd = (*env)->CallStaticIntMethod(env, drives, open_doc, activity, (*env)->NewStringUTF(env, tree),
                                     (*env)->NewStringUTF(env, id));
    if (failed(env))
        fd = -1;
    end(env);
    return fd;
}
