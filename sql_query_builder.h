#pragma once

#include <string>
#include <vector>
#include <map>

class SqlSelectQueryBuilder {
private:
	std::vector<std::string> columns;
	std::string table;
	std::map<std::string, std::string> conditions;
public:
	SqlSelectQueryBuilder& AddColumn(const std::string& column) {
		columns.push_back(column);
		return *this;
	}

	SqlSelectQueryBuilder& AddFrom(const std::string& table_name) {
		table = table_name;
		return *this;
	}

	SqlSelectQueryBuilder& AddWhere(const std::string& key, const std::string& value) {
		conditions[key] = value;
		return *this;
	}

	std::string BuildQuery() const {
		std::string query = "SELECT ";
		
		if (columns.empty()) {
			query += "*";
		}

		else {
			for (size_t i = 0; i < columns.size(); ++i) {
				query += columns[i];

				if (i < columns.size() - 1) {
					query += ", ";
				}
			}
		}

		query += " FROM " + table;

		if (!conditions.empty()) {
			query += " WHERE ";

			for (auto it = conditions.begin(); it != conditions.end(); ++it) {
				if (it != conditions.begin()) {
					query += " AND ";
				}

				query += it->first + "=" + it->second;
			}
		}
		query += ";";
		return query;
	}

	SqlSelectQueryBuilder& AddColumns(const std::vector<std::string>& new_columns) noexcept {
		for (const auto& column : new_columns) {
			columns.push_back(column);
		}

		return *this;
	}

	SqlSelectQueryBuilder& AddWhere(const std::map<std::string, std::string>& kv) noexcept {
		for (const auto& condition : kv) {
			conditions[condition.first] = condition.second;
		}

		return *this;
	}
};
