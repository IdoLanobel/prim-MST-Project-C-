#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <malloc.h>
#include <stdbool.h>
#include <limits.h>
#include <stdlib.h>

#define WHITE "White"
#define GRAY "Gray"
#define BLACK "Black"


typedef struct {
	int neighbor;
	int cost;
} Edge;
typedef struct edge_node {
	Edge e;
	struct edge_node* next;
} EdgeNode;
typedef struct {
	EdgeNode* head;
	EdgeNode* tail;
} EdgeList;
typedef struct {
	int computer;
	int min;
} Candidate;
typedef struct candidate_node {
	Candidate c;
	struct candidate_node* next;
	struct candidate_node* prev;
} CandidateNode;
typedef struct {
	CandidateNode* head;
	CandidateNode* tail;
} CandidateList;

void NullNetwork(EdgeList net[], int n);
void addEdge(EdgeList* list, int neighbor, int price);
EdgeList* build_net(int n);
void NullCandidate(CandidateList* canlst);
int* build_prim_tree(EdgeList net[], int n);
int DeleteMin(CandidateList* priority);
void DecreaseKey(CandidateNode** loc, int v, int curr);
void BuildPriority(CandidateList* priority, CandidateNode** location, int n);
EdgeList* build_paths(int* tree, int n);
void find_and_print_path(EdgeList primpaths[], int n, int first, int last);
void FindPath(int u, char** colors, int n, int* parent, int last, EdgeList primpaths[]);
void PrintPath(int v, int* parent, int first);