/***************************************************************************//**
 * @file calculator.c
 * Implementation of the calculator.
 ******************************************************************************/

#include "calculator.h"
#include "vec.h"

/* ******************************************************* private interface */

static int visitExpr(Calculator *self, const Expr *expr) {
	// TODO: eventuell Ergänzungen vornehmen
	switch (expr->tag) {
	case EXPR_INT:
		return expr->val;
		
	case EXPR_VAR:
		return self->variablen_werte[expr->var - 'a'];
		
	case EXPR_ADD:
		return visitExpr(self, expr->op.lhs) + visitExpr(self, expr->op.rhs);
		
		
	case EXPR_SUB:
		return visitExpr(self, expr->op.lhs) - visitExpr(self, expr->op.rhs);

		
	case EXPR_MUL:
		return visitExpr(self, expr->op.lhs) * visitExpr(self, expr->op.rhs);

		
	case EXPR_DIV:
		return visitExpr(self, expr->op.lhs) / visitExpr(self, expr->op.rhs);

	}
	return 0;
}


static int visitStmt(Calculator *self, const Stmt *stmt) {
	// TODO: eventuell Ergänzungen vornehmen
	switch (stmt->tag) {
	case STMT_EXPR:
		return visitExpr(self, &stmt->expr);
		
		
	case STMT_SET:{
		int value = visitExpr(self, &stmt->set.expr);
		self ->variablen_werte[stmt->set.var - 'a'] = value;
		return value;
	}
	}
	return 0;
}

static int visitRoot(Calculator *self, const Root *root) {
	// TODO: eventuell Ergänzungen vornehmen
	int result = 0;
	vecForEach(const Stmt *stmt, root->stmt_list) {
		result = visitStmt(self, stmt);
	}
	return result;
}

/* ******************************************************** public interface */

int calculatorCalc(Calculator *self, Root *root) {
	// TODO: eventuell Ergänzungen vornehmen
	return visitRoot(self, root);
}

/* *************************************************************** unit tests */

#ifdef TEST
#include <stdio.h>

#define EXPECT(COND) \
	if (!(COND)) { \
		fprintf(stderr, #COND " failed "); \
		return false; \
	}

bool calc_add(void) {
	Calculator calc;
	Root root = rootFromStmt(stmtFromExpr(
		exprFromAdd(
			exprFromInt(4),
			exprFromInt(2)
		)
	));
	
	EXPECT(calculatorCalc(&calc, &root) == 6);
	return true;
}

bool calc_sub(void) {
	Calculator calc;
	Root root = rootFromStmt(stmtFromExpr(
		exprFromSub(
			exprFromInt(4),
			exprFromInt(2)
		)
	));
	
	EXPECT(calculatorCalc(&calc, &root) == 2);
	return true;
}

bool calc_mul(void) {
	Calculator calc;
	Root root = rootFromStmt(stmtFromExpr(
		exprFromMul(
			exprFromInt(4),
			exprFromInt(2)
		)
	));
	
	EXPECT(calculatorCalc(&calc, &root) == 8);
	return true;
}

bool calc_div(void) {
	Calculator calc;
	Root root = rootFromStmt(stmtFromExpr(
		exprFromDiv(
			exprFromInt(4),
			exprFromInt(2)
		)
	));
	
	EXPECT(calculatorCalc(&calc, &root) == 2);
	return true;
}

bool calc_set(void) {
	Calculator calc;
	Root root = rootFromStmt(stmtFromSet('a', exprFromInt(1)));
	rootPushStmt(&root, stmtFromExpr(exprFromVar('a')));
	
	EXPECT(calculatorCalc(&calc, &root) == 1);
	return true;
}

bool calc_vars(void) {
	Root root = rootFromStmt(stmtFromSet('i', exprFromInt(1)));
	
	rootPushStmt(&root, stmtFromSet('j', exprFromInt(2)));
	rootPushStmt(&root, stmtFromExpr(
		exprFromAdd(exprFromVar('i'), exprFromVar('j'))
	));
	
	Calculator calc;
	EXPECT(calculatorCalc(&calc, &root) == 3);
	return true;
}

#endif
